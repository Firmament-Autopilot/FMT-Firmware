#include "dronecan_dna.h"
#include "dronecan.h"

#include "module/file_manager/file_manager.h"
#include "module/workqueue/workqueue_manager.h"
#include "uavcan.protocol.dynamic_node_id.Allocation.h"

/*
 * Dynamic node ID allocation server (uavcan.protocol.dynamic_node_id,
 * non-redundant server):
 * - an anonymous node sends its 16 byte unique id in three steps (6, 6
 *   and 4 bytes); each step is answered with the part received so far,
 *   the last one also with the allocated node id;
 * - a follow-up step later than FOLLOWUP_TIMEOUT_MS starts over;
 * - a known unique id gets its old node id. Otherwise the preferred node
 *   id of the request is used if it is free, else the next free id above,
 *   then below it (125 down if there is no preference). An id is free if
 *   it is not in the table, not this node and has never been seen in a
 *   NodeStatus, so static nodes are not given away;
 * - the table is kept in DRONECAN_DNA_TABLE_FILE, written in the low
 *   priority work queue after each new allocation.
 */

#define FOLLOWUP_TIMEOUT_MS UAVCAN_PROTOCOL_DYNAMIC_NODE_ID_ALLOCATION_FOLLOWUP_TIMEOUT_MS
#define MAX_ALLOC_NODE_ID   125
#define UID_LEN             16

struct dna_entry {
    bool valid;
    uint8_t unique_id[UID_LEN];
};

static struct dna_entry dna_table[MAX_ALLOC_NODE_ID + 1];
static struct rt_mutex dna_lock;
static bool server_running;

/* allocation in progress */
static uint8_t pending_uid[UID_LEN];
static uint8_t pending_len;
static uint32_t pending_ms;

/* the transfer id of a message type must increase with each transfer */
static uint8_t allocation_transfer_id;

static struct WorkItem save_work;
static volatile bool save_scheduled;

static int hex_value(char c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

/* parse "<node_id> <32 hex digits>" */
static bool parse_line(const char* line, uint8_t* node_id, uint8_t uid[UID_LEN])
{
    uint32_t id = 0;

    while (*line == ' ') {
        line++;
    }
    if (*line < '0' || *line > '9') {
        return false;
    }
    while (*line >= '0' && *line <= '9') {
        id = id * 10 + (uint32_t)(*line++ - '0');
    }
    while (*line == ' ') {
        line++;
    }
    for (uint8_t i = 0; i < UID_LEN; i++) {
        int h = hex_value(line[2 * i]);
        int l = hex_value(line[2 * i + 1]);
        if (h < 0 || l < 0) {
            return false;
        }
        uid[i] = (uint8_t)((h << 4) | l);
    }
    if (id < CANARD_MIN_NODE_ID || id > MAX_ALLOC_NODE_ID) {
        return false;
    }
    *node_id = (uint8_t)id;
    return true;
}
static void save_table_work(void* parameter)
{
    static struct dna_entry snapshot[MAX_ALLOC_NODE_ID + 1];
    const char* tmp_file = DRONECAN_DNA_TABLE_FILE ".tmp";
    int fd;

    (void)parameter;

    rt_mutex_take(&dna_lock, RT_WAITING_FOREVER);
    memcpy(snapshot, dna_table, sizeof(snapshot));
    save_scheduled = false;
    rt_mutex_release(&dna_lock);

    /* write a new file, then replace the old one */
    fd = open(tmp_file, O_CREAT | O_TRUNC | O_WRONLY);
    if (fd < 0) {
        printf("dronecan: fail to create %s\n", tmp_file);
        return;
    }
    fm_fprintf(fd, "# DroneCAN node id allocation: <node id> <unique id>\n");
    for (uint8_t id = CANARD_MIN_NODE_ID; id <= MAX_ALLOC_NODE_ID; id++) {
        if (!snapshot[id].valid) {
            continue;
        }
        fm_fprintf(fd, "%d ", id);
        for (uint8_t i = 0; i < UID_LEN; i++) {
            fm_fprintf(fd, "%02x", snapshot[id].unique_id[i]);
        }
        fm_fprintf(fd, "\n");
    }
    close(fd);

    unlink(DRONECAN_DNA_TABLE_FILE);
    if (rename(tmp_file, DRONECAN_DNA_TABLE_FILE) != 0) {
        printf("dronecan: fail to write %s\n", DRONECAN_DNA_TABLE_FILE);
    }
}

static void schedule_save(void)
{
    WorkQueue_t wq;

    if (save_scheduled) {
        return;
    }
    wq = workqueue_find("wq:lp_work");
    if (wq == NULL) {
        return;
    }
    save_work.name = "dna_save";
    save_work.period = 0;
    save_work.schedule_time = 0;
    save_work.parameter = NULL;
    save_work.run = save_table_work;
    if (workqueue_schedule_work(wq, &save_work) == FMT_EOK) {
        save_scheduled = true;
    }
}

static void load_table(void)
{
    char line[64];
    int fd, n, len = 0;
    char c;
    uint8_t id;
    uint8_t uid[UID_LEN];

    fd = open(DRONECAN_DNA_TABLE_FILE, O_RDONLY);
    if (fd < 0) {
        return;
    }
    /* one character at a time, the file is small */
    while ((n = read(fd, &c, 1)) >= 0) {
        if (n == 0 || c == '\n') {
            line[len] = '\0';
            if (parse_line(line, &id, uid)) {
                dna_table[id].valid = true;
                memcpy(dna_table[id].unique_id, uid, UID_LEN);
            }
            len = 0;
            if (n == 0) {
                break;
            }
        } else if (c != '\r' && len < (int)sizeof(line) - 1) {
            line[len++] = c;
        }
    }
    close(fd);
}

static bool node_id_is_free(uint8_t id)
{
    const struct dronecan_node_info* info = dronecan_get_node_info(id);

    return id != dronecan_get_node_id() && !dna_table[id].valid && (info == NULL || info->last_seen_ms == 0);
}

/* return the node id for the unique id, 0 if there is no free id */
static uint8_t allocate_node_id(const uint8_t uid[UID_LEN], uint8_t preferred)
{
    uint8_t start, id = 0;

    for (uint8_t i = CANARD_MIN_NODE_ID; i <= MAX_ALLOC_NODE_ID; i++) {
        if (dna_table[i].valid && memcmp(dna_table[i].unique_id, uid, UID_LEN) == 0) {
            return i;
        }
    }

    start = (preferred >= CANARD_MIN_NODE_ID && preferred <= MAX_ALLOC_NODE_ID) ? preferred : MAX_ALLOC_NODE_ID;
    /* the preferred id and up, then down */
    for (uint8_t i = start; i <= MAX_ALLOC_NODE_ID && id == 0; i++) {
        if (node_id_is_free(i)) {
            id = i;
        }
    }
    for (uint8_t i = start - 1; i >= CANARD_MIN_NODE_ID && id == 0; i--) {
        if (node_id_is_free(i)) {
            id = i;
        }
    }
    if (id == 0) {
        return 0;
    }

    dna_table[id].valid = true;
    memcpy(dna_table[id].unique_id, uid, UID_LEN);
    schedule_save();

    return id;
}
static void send_allocation(uint8_t node_id, const uint8_t* uid, uint8_t len)
{
    static uint8_t buffer[UAVCAN_PROTOCOL_DYNAMIC_NODE_ID_ALLOCATION_MAX_SIZE];
    struct uavcan_protocol_dynamic_node_id_Allocation msg;

    memset(&msg, 0, sizeof(msg));
    msg.node_id = node_id;
    /* always false in the messages of the server */
    msg.first_part_of_unique_id = false;
    msg.unique_id.len = len;
    memcpy(msg.unique_id.data, uid, len);

    uint16_t size = uavcan_protocol_dynamic_node_id_Allocation_encode(&msg, buffer);

    dronecan_broadcast(UAVCAN_PROTOCOL_DYNAMIC_NODE_ID_ALLOCATION_SIGNATURE,
                       UAVCAN_PROTOCOL_DYNAMIC_NODE_ID_ALLOCATION_ID,
                       &allocation_transfer_id,
                       CANARD_TRANSFER_PRIORITY_LOW,
                       buffer,
                       size);
}

static void handle_allocation(CanardRxTransfer* transfer)
{
    struct uavcan_protocol_dynamic_node_id_Allocation msg;
    uint32_t now = systime_now_ms();
    uint8_t len;

    /* only requests of anonymous nodes, not the messages of other servers */
    if (transfer->source_node_id != CANARD_BROADCAST_NODE_ID) {
        return;
    }
    if (uavcan_protocol_dynamic_node_id_Allocation_decode(transfer, &msg)) {
        return;
    }
    len = msg.unique_id.len;
    if (len == 0 || len > UAVCAN_PROTOCOL_DYNAMIC_NODE_ID_ALLOCATION_MAX_LENGTH_OF_UNIQUE_ID_IN_REQUEST) {
        return;
    }

    rt_mutex_take(&dna_lock, RT_WAITING_FOREVER);

    if (msg.first_part_of_unique_id) {
        /* a first part always starts over */
        pending_len = 0;
    } else if (pending_len == 0 || now - pending_ms > FOLLOWUP_TIMEOUT_MS || pending_len + len > UID_LEN) {
        /* follow-up without a valid first part */
        pending_len = 0;
        rt_mutex_release(&dna_lock);
        return;
    }

    memcpy(&pending_uid[pending_len], msg.unique_id.data, len);
    pending_len += len;
    pending_ms = now;

    if (pending_len < UID_LEN) {
        /* echo the part received so far */
        send_allocation(0, pending_uid, pending_len);
    } else {
        uint8_t node_id = allocate_node_id(pending_uid, msg.node_id);
        if (node_id != 0) {
            send_allocation(node_id, pending_uid, UID_LEN);
        } else {
            printf("dronecan: no free node id\n");
        }
        pending_len = 0;
    }

    rt_mutex_release(&dna_lock);
}

bool dronecan_dna_server_running(void)
{
    return server_running;
}

bool dronecan_dna_get_entry(uint8_t node_id, uint8_t unique_id[16])
{
    bool valid = false;

    if (!server_running || node_id < CANARD_MIN_NODE_ID || node_id > MAX_ALLOC_NODE_ID) {
        return false;
    }

    rt_mutex_take(&dna_lock, RT_WAITING_FOREVER);
    if (dna_table[node_id].valid) {
        memcpy(unique_id, dna_table[node_id].unique_id, UID_LEN);
        valid = true;
    }
    rt_mutex_release(&dna_lock);

    return valid;
}

fmt_err_t dronecan_dna_clear(void)
{
    if (!server_running) {
        return FMT_ENOSYS;
    }

    rt_mutex_take(&dna_lock, RT_WAITING_FOREVER);
    memset(dna_table, 0, sizeof(dna_table));
    rt_mutex_release(&dna_lock);

    unlink(DRONECAN_DNA_TABLE_FILE);

    return FMT_EOK;
}

fmt_err_t dronecan_dna_server_init(void)
{
    if (server_running) {
        return FMT_EOK;
    }
    if (!dronecan_is_initialized()) {
        return FMT_ENOSYS;
    }

    if (rt_mutex_init(&dna_lock, "dna", RT_IPC_FLAG_PRIO) != RT_EOK) {
        return FMT_ERROR;
    }

    load_table();

    FMT_TRY(dronecan_subscribe(UAVCAN_PROTOCOL_DYNAMIC_NODE_ID_ALLOCATION_ID,
                               UAVCAN_PROTOCOL_DYNAMIC_NODE_ID_ALLOCATION_SIGNATURE,
                               handle_allocation));

    server_running = true;

    return FMT_EOK;
}
