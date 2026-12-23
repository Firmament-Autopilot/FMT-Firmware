#include "dronecan.h"
#include "canard.h"
#include "dronecan_drv.h"
#include "dronecan_slcan.h"
#include "dronecan_timesync.h"

#include "module/log/mlog.h"

#include "uavcan.protocol.GetNodeInfo.h"
#include "uavcan.protocol.NodeStatus.h"

#include "board.h"

/* src/startup.c, a weak default the target can replace */
bool get_device_uid(uint32_t uid[3]);

/*
 * DroneCAN node: NodeStatus at 1 Hz, GetNodeInfo server, a table of the
 * nodes seen on the bus, and a subscription list so the drivers receive
 * the message types they need. libcanard is not thread safe, every access
 * to the instance is done with canard_lock held. The lock is recursive,
 * so a handler can broadcast.
 *
 * Redundant buses: every frame is sent on all buses and the frames of all
 * buses are received; libcanard keeps a transfer on the bus it started on
 * (iface_id) and drops the copies. A frame is taken from the queue when all
 * error active buses took it, or after TX_BUS_GIVE_UP_MS if a bus stays full.
 *
 * Logged (mlog): DroneCAN_Node for each NodeStatus received, DroneCAN_Self
 * and DroneCAN_Bus (per bus) once a second.
 */

/* frames handled per loop, the loop runs every millisecond */
#define MAX_RX_FRAMES_PER_LOOP     16
/* incomplete multi-frame transfers are dropped after this time */
#define STALE_TRANSFER_CLEANUP_MS  1000
#define DRONECAN_MAX_SUBSCRIPTIONS 16
#define DRONECAN_MAX_NODE_ID       127
#define TX_BUS_GIVE_UP_MS          10

/* GetNodeInfo name, the target can define its own */
#ifndef DRONECAN_NODE_NAME
    #define DRONECAN_NODE_NAME TARGET_NAME
#endif

struct dronecan_subscription {
    uint16_t data_type_id;
    uint64_t signature;
    dronecan_handler_t handler;
};

static CanardInstance g_canard;            ///< The library instance
static uint8_t g_canard_memory_pool[4096]; ///< Arena for memory allocation, used by the library
static struct rt_mutex canard_lock;
static rt_device_t can_dev[DRONECAN_MAX_BUS_NUM];
static const char* can_dev_name[DRONECAN_MAX_BUS_NUM];
static uint8_t bus_num;
static bool initialized;
static struct dronecan_health self_health;

/* buses that took the frame at the head of the tx queue */
static uint8_t tx_head_done;
static uint32_t tx_head_ms;

/* run the loop again when a tx mailbox is free */
static void (*wakeup_hook)(void);
static volatile bool tx_waiting;

/* mlog */
typedef struct __attribute__((packed)) {
    uint32_t timestamp;
    uint8_t node_id;
    uint8_t health;
    uint8_t mode;
    uint8_t sub_mode;
    uint32_t uptime;
    uint16_t vendor_status;
} dronecan_node_log_t;

typedef struct __attribute__((packed)) {
    uint32_t timestamp;
    uint8_t health;
    uint8_t mode;
    uint16_t vendor_status;
} dronecan_self_log_t;

typedef struct __attribute__((packed)) {
    uint32_t timestamp;
    uint8_t bus;
    uint8_t state;
    uint8_t tx_err_cnt;
    uint8_t rx_err_cnt;
    uint32_t tx_frames;
    uint32_t rx_frames;
    uint32_t rx_overflow;
    uint32_t tx_timeout;
} dronecan_bus_log_t;

static mlog_elem_t DroneCAN_Node_Elems[] = {
    MLOG_ELEMENT(timestamp, MLOG_UINT32),
    MLOG_ELEMENT(node_id, MLOG_UINT8),
    MLOG_ELEMENT(health, MLOG_UINT8),
    MLOG_ELEMENT(mode, MLOG_UINT8),
    MLOG_ELEMENT(sub_mode, MLOG_UINT8),
    MLOG_ELEMENT(uptime, MLOG_UINT32),
    MLOG_ELEMENT(vendor_status, MLOG_UINT16),
};
MLOG_BUS_DEFINE(DroneCAN_Node, DroneCAN_Node_Elems);

static mlog_elem_t DroneCAN_Self_Elems[] = {
    MLOG_ELEMENT(timestamp, MLOG_UINT32),
    MLOG_ELEMENT(health, MLOG_UINT8),
    MLOG_ELEMENT(mode, MLOG_UINT8),
    MLOG_ELEMENT(vendor_status, MLOG_UINT16),
};
MLOG_BUS_DEFINE(DroneCAN_Self, DroneCAN_Self_Elems);

static mlog_elem_t DroneCAN_Bus_Elems[] = {
    MLOG_ELEMENT(timestamp, MLOG_UINT32),
    MLOG_ELEMENT(bus, MLOG_UINT8),
    MLOG_ELEMENT(state, MLOG_UINT8),
    MLOG_ELEMENT(tx_err_cnt, MLOG_UINT8),
    MLOG_ELEMENT(rx_err_cnt, MLOG_UINT8),
    MLOG_ELEMENT(tx_frames, MLOG_UINT32),
    MLOG_ELEMENT(rx_frames, MLOG_UINT32),
    MLOG_ELEMENT(rx_overflow, MLOG_UINT32),
    MLOG_ELEMENT(tx_timeout, MLOG_UINT32),
};
MLOG_BUS_DEFINE(DroneCAN_Bus, DroneCAN_Bus_Elems);

static int node_log_id = -1, self_log_id = -1, bus_log_id = -1;

static struct dronecan_subscription subscriptions[DRONECAN_MAX_SUBSCRIPTIONS];
static uint8_t subscription_num;

static struct dronecan_node_info node_table[DRONECAN_MAX_NODE_ID + 1];

static void fill_node_status(struct uavcan_protocol_NodeStatus* status)
{
    memset(status, 0, sizeof(*status));
    status->health = self_health.health;
    status->mode = self_health.mode;
    status->vendor_specific_status_code = self_health.vendor_status;
    status->uptime_sec = systime_now_ms() / 1000;
}

static void handle_get_node_info(CanardInstance* ins, CanardRxTransfer* transfer)
{
    static uint8_t buffer[UAVCAN_PROTOCOL_GETNODEINFO_RESPONSE_MAX_SIZE];
    static struct uavcan_protocol_GetNodeInfoResponse rsp;
    uint32_t uid[3];
    uint8_t transfer_id = transfer->transfer_id;

    memset(&rsp, 0, sizeof(rsp));
    fill_node_status(&rsp.status);

    rsp.software_version.major = FMT_MAJOR_VERSION;
    rsp.software_version.minor = FMT_MINOR_VERSION;

    /* 96-bit MCU unique id, the last 4 bytes are 0 */
    if (get_device_uid(uid)) {
        memcpy(rsp.hardware_version.unique_id, uid, sizeof(uid));
    }

    rsp.name.len = strlen(DRONECAN_NODE_NAME);
    if (rsp.name.len > sizeof(rsp.name.data)) {
        rsp.name.len = sizeof(rsp.name.data);
    }
    memcpy(rsp.name.data, DRONECAN_NODE_NAME, rsp.name.len);

    uint16_t len = uavcan_protocol_GetNodeInfoResponse_encode(&rsp, buffer);

    /* a response uses the transfer id of the request */
    canardRequestOrRespond(ins,
                           transfer->source_node_id,
                           UAVCAN_PROTOCOL_GETNODEINFO_SIGNATURE,
                           UAVCAN_PROTOCOL_GETNODEINFO_ID,
                           &transfer_id,
                           transfer->priority,
                           CanardResponse,
                           buffer,
                           len);
}

static void handle_node_status(CanardRxTransfer* transfer)
{
    struct uavcan_protocol_NodeStatus msg;
    uint8_t id = transfer->source_node_id;

    if (id == CANARD_BROADCAST_NODE_ID || id > DRONECAN_MAX_NODE_ID) {
        return;
    }
    if (uavcan_protocol_NodeStatus_decode(transfer, &msg)) {
        /* decode error */
        return;
    }

    node_table[id].last_seen_ms = systime_now_ms();
    /* 0 means never seen */
    if (node_table[id].last_seen_ms == 0) {
        node_table[id].last_seen_ms = 1;
    }
    node_table[id].uptime_sec = msg.uptime_sec;
    node_table[id].health = msg.health;
    node_table[id].mode = msg.mode;
    node_table[id].vendor_status = msg.vendor_specific_status_code;

    if (node_log_id >= 0) {
        dronecan_node_log_t log = {
            .timestamp = systime_now_ms(),
            .node_id = id,
            .health = msg.health,
            .mode = msg.mode,
            .sub_mode = msg.sub_mode,
            .uptime = msg.uptime_sec,
            .vendor_status = msg.vendor_specific_status_code,
        };
        mlog_push_msg((uint8_t*)&log, node_log_id, sizeof(log));
    }
}

static void onTransferReceived(CanardInstance* ins, CanardRxTransfer* transfer)
{
    /* service requests to this node. Service and message ids overlap (1 is
     * both GetNodeInfo and Allocation), so check the transfer type first */
    if (transfer->transfer_type == CanardTransferTypeRequest) {
        switch (transfer->data_type_id) {
        case UAVCAN_PROTOCOL_GETNODEINFO_ID:
            handle_get_node_info(ins, transfer);
            break;
        }
        return;
    }

    if (transfer->transfer_type != CanardTransferTypeBroadcast) {
        return;
    }

    if (transfer->data_type_id == UAVCAN_PROTOCOL_NODESTATUS_ID) {
        handle_node_status(transfer);
    }

    for (uint8_t i = 0; i < subscription_num; i++) {
        if (subscriptions[i].data_type_id == transfer->data_type_id) {
            subscriptions[i].handler(transfer);
        }
    }
}

static bool shouldAcceptTransfer(const CanardInstance* ins,
                                 uint64_t* out_data_type_signature,
                                 uint16_t data_type_id,
                                 CanardTransferType transfer_type,
                                 uint8_t source_node_id)
{
    (void)ins;
    (void)source_node_id;

    if (transfer_type == CanardTransferTypeRequest) {
        switch (data_type_id) {
        case UAVCAN_PROTOCOL_GETNODEINFO_ID:
            *out_data_type_signature = UAVCAN_PROTOCOL_GETNODEINFO_SIGNATURE;
            return true;
        }
        return false;
    }

    if (transfer_type != CanardTransferTypeBroadcast) {
        return false;
    }

    if (data_type_id == UAVCAN_PROTOCOL_NODESTATUS_ID) {
        *out_data_type_signature = UAVCAN_PROTOCOL_NODESTATUS_SIGNATURE;
        return true;
    }

    for (uint8_t i = 0; i < subscription_num; i++) {
        if (subscriptions[i].data_type_id == data_type_id) {
            *out_data_type_signature = subscriptions[i].signature;
            return true;
        }
    }

    return false;
}
static void log_status(void)
{
    struct can_status status;
    uint32_t now = systime_now_ms();

    if (self_log_id >= 0) {
        dronecan_self_log_t log = {
            .timestamp = now,
            .health = self_health.health,
            .mode = self_health.mode,
            .vendor_status = self_health.vendor_status,
        };
        mlog_push_msg((uint8_t*)&log, self_log_id, sizeof(log));
    }

    for (uint8_t bus = 0; bus < bus_num && bus_log_id >= 0; bus++) {
        if (dronecan_get_bus_status(bus, &status) != FMT_EOK) {
            continue;
        }
        dronecan_bus_log_t log = {
            .timestamp = now,
            .bus = bus,
            .state = status.state,
            .tx_err_cnt = status.tx_err_cnt,
            .rx_err_cnt = status.rx_err_cnt,
            .tx_frames = status.tx_frames,
            .rx_frames = status.rx_frames,
            .rx_overflow = status.rx_overflow,
            .tx_timeout = status.tx_timeout,
        };
        mlog_push_msg((uint8_t*)&log, bus_log_id, sizeof(log));
    }
}

static void send_node_status(void)
{
    static uint8_t buffer[UAVCAN_PROTOCOL_NODESTATUS_MAX_SIZE];
    static struct uavcan_protocol_NodeStatus msg;
    static uint8_t transfer_id;

    fill_node_status(&msg);
    uint16_t len = uavcan_protocol_NodeStatus_encode(&msg, buffer);

    dronecan_broadcast(UAVCAN_PROTOCOL_NODESTATUS_SIGNATURE,
                       UAVCAN_PROTOCOL_NODESTATUS_ID,
                       &transfer_id,
                       CANARD_TRANSFER_PRIORITY_LOW,
                       buffer,
                       len);
}

static void receive_frames(void)
{
    uint64_t timestamp = systime_now_us();
    CanardCANFrame rx_frame;

    for (uint8_t bus = 0; bus < bus_num; bus++) {
        for (uint8_t i = 0; i < MAX_RX_FRAMES_PER_LOOP; i++) {
            if (dronecanReceive(can_dev[bus], &rx_frame) <= 0) {
                break;
            }
            rx_frame.iface_id = bus;
            dronecan_slcan_report(bus, &rx_frame);
            canardHandleRxFrame(&g_canard, &rx_frame, timestamp);
        }
    }
}

/* frames of the SLCAN host: sent on its bus and given to this node, which
 * does not receive what its own controller sends */
static void send_slcan_frames(void)
{
    uint8_t bus = dronecan_slcan_bus();
    CanardCANFrame frame;

    if (bus >= bus_num) {
        return;
    }
    while (dronecan_slcan_peek_tx(&frame)) {
        if (dronecanTransmit(can_dev[bus], &frame) <= 0) {
            /* tx mailboxes are busy, try again when one is free */
            tx_waiting = true;
            break;
        }
        dronecan_slcan_pop_tx();
        frame.iface_id = bus;
        canardHandleRxFrame(&g_canard, &frame, systime_now_us());
    }
}

static void send_frames(void)
{
    const uint8_t all_buses = (1U << bus_num) - 1U;
    uint8_t required = 0;
    struct can_status status;

    /* a bus that is error passive or bus off (e.g. no other node on it) gets
     * the frames it can take, but the queue does not wait for it */
    for (uint8_t bus = 0; bus < bus_num; bus++) {
        if (dronecan_get_bus_status(bus, &status) != FMT_EOK || status.state == CAN_STATE_ACTIVE) {
            required |= 1U << bus;
        }
    }
    if (required == 0) {
        required = all_buses;
    }

    for (const CanardCANFrame* txf = NULL; (txf = canardPeekTxQueue(&g_canard)) != NULL;) {
        bool sync_frame = dronecan_timesync_is_sync_frame(txf);

        if (tx_head_done == 0) {
            tx_head_ms = systime_now_ms();
        }
        for (uint8_t bus = 0; bus < bus_num; bus++) {
            if (tx_head_done & (1U << bus)) {
                continue;
            }
            uint64_t now_us = systime_now_us();
            if (dronecanTransmit(can_dev[bus], txf) > 0) {
                if (sync_frame && tx_head_done == 0) {
                    dronecan_timesync_frame_sent(now_us);
                }
                tx_head_done |= 1U << bus;
                /* the SLCAN host sees the frames of this node too */
                dronecan_slcan_report(bus, txf);
            }
        }

        if ((tx_head_done & required) != required && systime_now_ms() - tx_head_ms < TX_BUS_GIVE_UP_MS) {
            /* tx mailboxes are busy, try again when one is free or in the
             * next loop. A frame of the same CAN id waits for the previous
             * one, so a multi-frame transfer goes out one frame per wakeup */
            tx_waiting = true;
            break;
        }
        /* all buses took it, or a bus stays full and loses this frame */
        tx_head_done = 0;
        canardPopTxQueue(&g_canard);
    }
}

int16_t dronecan_broadcast(uint64_t data_type_signature,
                           uint16_t data_type_id,
                           uint8_t* inout_transfer_id,
                           uint8_t priority,
                           const void* payload,
                           uint16_t payload_len)
{
    int16_t ret;

    if (!initialized) {
        return -CANARD_ERROR_INVALID_ARGUMENT;
    }

    rt_mutex_take(&canard_lock, RT_WAITING_FOREVER);
    ret = canardBroadcast(&g_canard, data_type_signature, data_type_id, inout_transfer_id, priority, payload, payload_len);
    rt_mutex_release(&canard_lock);

    /* send it now, not in the next loop */
    if (ret > 0 && wakeup_hook != NULL) {
        wakeup_hook();
    }

    return ret;
}

static rt_err_t can_tx_done(rt_device_t dev, void* buffer)
{
    (void)dev;
    (void)buffer;

    /* interrupt context */
    if (tx_waiting && wakeup_hook != NULL) {
        tx_waiting = false;
        wakeup_hook();
    }

    return RT_EOK;
}

void dronecan_set_wakeup_hook(void (*hook)(void))
{
    wakeup_hook = hook;
}

fmt_err_t dronecan_subscribe(uint16_t data_type_id, uint64_t data_type_signature, dronecan_handler_t handler)
{
    rt_base_t level;

    if (handler == NULL) {
        return FMT_EINVAL;
    }
    if (subscription_num >= DRONECAN_MAX_SUBSCRIPTIONS) {
        return FMT_EFULL;
    }

    level = rt_hw_interrupt_disable();
    subscriptions[subscription_num].data_type_id = data_type_id;
    subscriptions[subscription_num].signature = data_type_signature;
    subscriptions[subscription_num].handler = handler;
    subscription_num++;
    rt_hw_interrupt_enable(level);

    return FMT_EOK;
}

const struct dronecan_node_info* dronecan_get_node_info(uint8_t node_id)
{
    if (node_id == CANARD_BROADCAST_NODE_ID || node_id > DRONECAN_MAX_NODE_ID) {
        return NULL;
    }
    return &node_table[node_id];
}

bool dronecan_node_is_online(uint8_t node_id)
{
    const struct dronecan_node_info* info = dronecan_get_node_info(node_id);
    uint32_t last_seen;

    if (info == NULL || info->last_seen_ms == 0) {
        return false;
    }
    /* signed: the dronecan thread may update it after now was read */
    last_seen = info->last_seen_ms;
    return (int32_t)(systime_now_ms() - last_seen) < DRONECAN_NODE_OFFLINE_TIMEOUT_MS;
}

bool dronecan_is_initialized(void)
{
    return initialized;
}

uint8_t dronecan_get_node_id(void)
{
    return initialized ? canardGetLocalNodeID(&g_canard) : CANARD_BROADCAST_NODE_ID;
}

uint8_t dronecan_get_bus_num(void)
{
    return bus_num;
}

const char* dronecan_get_bus_name(uint8_t bus)
{
    return bus < bus_num ? can_dev_name[bus] : NULL;
}

fmt_err_t dronecan_get_bus_status(uint8_t bus, struct can_status* status)
{
    if (bus >= bus_num) {
        return FMT_EINVAL;
    }
    memset(status, 0, sizeof(*status));

    return rt_device_control(can_dev[bus], CAN_GET_STATUS, status) == RT_EOK ? FMT_EOK : FMT_ENOSYS;
}

void dronecan_get_health(struct dronecan_health* health)
{
    *health = self_health;
}

fmt_err_t dronecan_init(const char* const can_device_names[], uint8_t num, uint8_t node_id)
{
    if (initialized) {
        return FMT_EBUSY;
    }
    if (node_id < CANARD_MIN_NODE_ID || node_id > CANARD_MAX_NODE_ID || num == 0 || num > DRONECAN_MAX_BUS_NUM) {
        return FMT_EINVAL;
    }

    for (uint8_t bus = 0; bus < num; bus++) {
        can_dev[bus] = rt_device_find(can_device_names[bus]);
        if (can_dev[bus] == NULL) {
            return FMT_EEMPTY;
        }
        /* the can hal only queues received frames with INT_RX */
        if (rt_device_open(can_dev[bus], RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX) != RT_EOK) {
            return FMT_ERROR;
        }
        can_dev_name[bus] = can_device_names[bus];
        rt_device_set_tx_complete(can_dev[bus], can_tx_done);
    }
    bus_num = num;

    node_log_id = mlog_get_bus_id("DroneCAN_Node");
    self_log_id = mlog_get_bus_id("DroneCAN_Self");
    bus_log_id = mlog_get_bus_id("DroneCAN_Bus");

    self_health.health = UAVCAN_PROTOCOL_NODESTATUS_HEALTH_OK;
    self_health.mode = UAVCAN_PROTOCOL_NODESTATUS_MODE_INITIALIZATION;

    if (rt_mutex_init(&canard_lock, "canard", RT_IPC_FLAG_PRIO) != RT_EOK) {
        return FMT_ERROR;
    }

    canardInit(&g_canard,
               g_canard_memory_pool,
               sizeof(g_canard_memory_pool),
               onTransferReceived,
               shouldAcceptTransfer,
               NULL);

    canardSetLocalNodeID(&g_canard, node_id);

    initialized = true;

    return FMT_EOK;
}

void dronecan_loop(uint32_t time_ms)
{
    static uint32_t last_status_ms = 0;
    static uint32_t last_cleanup_ms = 0;

    if (!initialized) {
        return;
    }

    if (time_ms - last_status_ms >= 1000) {
        last_status_ms = time_ms;
        dronecan_check_health(&self_health);
        send_node_status();
        log_status();
    }
    dronecan_timesync_loop(time_ms);

    rt_mutex_take(&canard_lock, RT_WAITING_FOREVER);

    if (time_ms - last_cleanup_ms >= STALE_TRANSFER_CLEANUP_MS) {
        last_cleanup_ms = time_ms;
        canardCleanupStaleTransfers(&g_canard, systime_now_us());
    }

    send_frames();
    receive_frames();
    send_slcan_frames();
    /* send the responses of the received requests in the same loop */
    send_frames();

    rt_mutex_release(&canard_lock);
}
