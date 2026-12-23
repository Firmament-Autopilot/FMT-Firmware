#include "dronecan_slcan.h"
#include "dronecan.h"

#include "module/param/param.h"

/* src/startup.c, a weak default the target can replace */
bool get_device_uid(uint32_t uid[3]);

#define SLCAN_CMD_MAX         40
#define SLCAN_OUT_SIZE        4096 /* power of 2 */
#define SLCAN_TX_QUEUE        32   /* power of 2 */
#define SLCAN_WRITE_CHUNK     512
#define SLCAN_HOST_TIMEOUT_MS 3000
#define SLCAN_THREAD_PRIO     (DRONECAN_THREAD_PRIORITY + 1)
#define SLCAN_STACK_SIZE      2048

#define EVENT_SLCAN_RX        (1 << 0)
#define EVENT_SLCAN_OUT       (1 << 1)

static param_t __param_list[] = {
    /* DroneCAN bus routed to SLCAN: 0 off, 1 the first bus of [dronecan],
       2 the second one. Read when the host opens the channel. */
    PARAM_UINT8(CAN_SLCAN_CPORT, 1),
};
PARAM_GROUP_DEFINE(DRONECAN, __param_list);

static const char hex_digit[] = "0123456789ABCDEF";

static rt_device_t slcan_dev;
static struct rt_event slcan_event;
static volatile uint8_t open_bus = DRONECAN_SLCAN_NO_BUS;
static volatile bool listen_only;

/* text to the host, written by the DroneCAN and the SLCAN thread */
static uint8_t out_buf[SLCAN_OUT_SIZE];
static volatile uint32_t out_head, out_tail;
static volatile uint32_t out_dropped;

/* frames from the host, SLCAN thread -> DroneCAN thread */
static CanardCANFrame tx_queue[SLCAN_TX_QUEUE];
static volatile uint32_t tx_head, tx_tail;

static bool out_put(const char* s, uint32_t len)
{
    rt_base_t level = rt_hw_interrupt_disable();

    if (SLCAN_OUT_SIZE - (out_head - out_tail) < len) {
        out_dropped++;
        rt_hw_interrupt_enable(level);
        return false;
    }
    for (uint32_t i = 0; i < len; i++) {
        out_buf[(out_head + i) & (SLCAN_OUT_SIZE - 1)] = (uint8_t)s[i];
    }
    out_head += len;
    rt_hw_interrupt_enable(level);

    rt_event_send(&slcan_event, EVENT_SLCAN_OUT);
    return true;
}

static uint32_t out_get(uint8_t* buf, uint32_t size)
{
    rt_base_t level = rt_hw_interrupt_disable();
    uint32_t n = out_head - out_tail;

    if (n > size) {
        n = size;
    }
    for (uint32_t i = 0; i < n; i++) {
        buf[i] = out_buf[(out_tail + i) & (SLCAN_OUT_SIZE - 1)];
    }
    out_tail += n;
    rt_hw_interrupt_enable(level);

    return n;
}

static void out_reset(void)
{
    rt_base_t level = rt_hw_interrupt_disable();
    out_tail = out_head;
    rt_hw_interrupt_enable(level);
}

static void out_str(const char* s)
{
    (void)out_put(s, strlen(s));
}

/* <T|t|R|r><id><dlc><data><timestamp ms, 0..59999>\r, as ArduPilot */
static uint32_t format_frame(char* p, const CanardCANFrame* f)
{
    char* start = p;
    bool ext = (f->id & CANARD_CAN_FRAME_EFF) != 0;
    bool rtr = (f->id & CANARD_CAN_FRAME_RTR) != 0;
    uint32_t id = f->id & (ext ? CANARD_CAN_EXT_ID_MASK : CANARD_CAN_STD_ID_MASK);
    uint8_t len = f->data_len > 8 ? 8 : f->data_len;
    uint16_t ts = (uint16_t)(systime_now_ms() % 60000U);

    *p++ = rtr ? (ext ? 'R' : 'r') : (ext ? 'T' : 't');
    for (int i = ext ? 7 : 2; i >= 0; i--) {
        *p++ = hex_digit[(id >> (4 * i)) & 0x0F];
    }
    *p++ = hex_digit[len];
    for (uint8_t i = 0; !rtr && i < len; i++) {
        *p++ = hex_digit[f->data[i] >> 4];
        *p++ = hex_digit[f->data[i] & 0x0F];
    }
    for (int i = 3; i >= 0; i--) {
        *p++ = hex_digit[(ts >> (4 * i)) & 0x0F];
    }
    *p++ = '\r';

    return (uint32_t)(p - start);
}

uint8_t dronecan_slcan_bus(void)
{
    return open_bus;
}

void dronecan_slcan_report(uint8_t bus, const CanardCANFrame* frame)
{
    char line[40];

    if (bus != open_bus || (frame->id & CANARD_CAN_FRAME_ERR)) {
        return;
    }
    (void)out_put(line, format_frame(line, frame));
}

bool dronecan_slcan_peek_tx(CanardCANFrame* frame)
{
    if (tx_head == tx_tail) {
        return false;
    }
    /* the head is read before the frame */
    __sync_synchronize();
    *frame = tx_queue[tx_tail & (SLCAN_TX_QUEUE - 1)];
    return true;
}

void dronecan_slcan_pop_tx(void)
{
    if (tx_head != tx_tail) {
        tx_tail++;
    }
}

static bool parse_hex(const char* s, int n, uint32_t* out)
{
    uint32_t v = 0;

    for (int i = 0; i < n; i++) {
        char c = s[i];
        v <<= 4;
        if (c >= '0' && c <= '9') {
            v |= (uint32_t)(c - '0');
        } else if (c >= 'A' && c <= 'F') {
            v |= (uint32_t)(c - 'A' + 10);
        } else if (c >= 'a' && c <= 'f') {
            v |= (uint32_t)(c - 'a' + 10);
        } else {
            return false;
        }
    }
    *out = v;
    return true;
}

/* t/T/r/R from the host: queue it for the DroneCAN thread */
static bool host_frame(const char* cmd, uint32_t cmd_len)
{
    bool ext = cmd[0] == 'T' || cmd[0] == 'R';
    bool rtr = cmd[0] == 'r' || cmd[0] == 'R';
    int id_len = ext ? 8 : 3;
    uint32_t id, dlc, byte;
    CanardCANFrame f = { 0 };

    if (open_bus == DRONECAN_SLCAN_NO_BUS || listen_only) {
        return false;
    }
    if (cmd_len < (uint32_t)(id_len + 2) || !parse_hex(&cmd[1], id_len, &id) || !parse_hex(&cmd[1 + id_len], 1, &dlc)) {
        return false;
    }
    if (dlc > 8 || id > (ext ? CANARD_CAN_EXT_ID_MASK : CANARD_CAN_STD_ID_MASK)) {
        return false;
    }
    if (!rtr && cmd_len < (uint32_t)(id_len + 2) + 2 * dlc) {
        return false;
    }
    for (uint32_t i = 0; !rtr && i < dlc; i++) {
        if (!parse_hex(&cmd[id_len + 2 + 2 * i], 2, &byte)) {
            return false;
        }
        f.data[i] = (uint8_t)byte;
    }
    f.id = id | (ext ? CANARD_CAN_FRAME_EFF : 0) | (rtr ? CANARD_CAN_FRAME_RTR : 0);
    f.data_len = (uint8_t)dlc;

    if (tx_head - tx_tail >= SLCAN_TX_QUEUE) {
        return false;
    }
    tx_queue[tx_head & (SLCAN_TX_QUEUE - 1)] = f;
    /* the frame is stored before the DroneCAN thread sees the new head */
    __sync_synchronize();
    tx_head++;

    return true;
}

static void open_channel(bool listen)
{
    uint8_t cport = PARAM_GET_UINT8(DRONECAN, CAN_SLCAN_CPORT);

    if (cport == 0 || cport > dronecan_get_bus_num()) {
        out_str("\a");
        return;
    }
    tx_tail = tx_head;
    listen_only = listen;
    open_bus = cport - 1;
    out_str("\r");
}

static void process_command(const char* cmd, uint32_t len)
{
    char resp[40];

    switch (cmd[0]) {
    case 'T':
    case 'R':
        out_str(host_frame(cmd, len) ? "Z\r" : "\a");
        break;
    case 't':
    case 'r':
        out_str(host_frame(cmd, len) ? "z\r" : "\a");
        break;
    case 'O':
        open_channel(false);
        break;
    case 'L':
        open_channel(true);
        break;
    case 'C':
        open_bus = DRONECAN_SLCAN_NO_BUS;
        out_str("\r");
        break;
    case 'S': /* bit rate: the bus keeps its own one */
    case 's':
    case 'M': /* acceptance filter: all frames are passed */
    case 'm':
    case 'U':
    case 'Z': /* the timestamp is always sent */
        out_str("\r");
        break;
    case 'F':
        out_str("F00\r");
        break;
    case 'V':
        out_str("V1010\r");
        break;
    case 'N': {
        uint32_t uid[3] = { 0 };
        char* p = resp;

        (void)get_device_uid(uid);
        *p++ = 'N';
        for (int w = 0; w < 3; w++) {
            for (int i = 7; i >= 0; i--) {
                *p++ = hex_digit[(uid[w] >> (4 * i)) & 0x0F];
            }
        }
        *p++ = '\r';
        (void)out_put(resp, (uint32_t)(p - resp));
    } break;
    default:
        out_str("\a");
        break;
    }
}

static rt_err_t slcan_rx_ind(rt_device_t dev, rt_size_t size)
{
    rt_event_send(&slcan_event, EVENT_SLCAN_RX);
    return RT_EOK;
}

static void slcan_entry(void* parameter)
{
    static uint8_t chunk[SLCAN_WRITE_CHUNK];
    char cmd[SLCAN_CMD_MAX + 1];
    uint32_t pos = 0;
    uint32_t last_write_ok_ms = systime_now_ms();
    rt_uint32_t recv_set;
    uint8_t buf[64];
    rt_size_t n;

    while (1) {
        (void)rt_event_recv(&slcan_event, EVENT_SLCAN_RX | EVENT_SLCAN_OUT, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, TICKS_FROM_MS(100), &recv_set);

        /* commands of the host, one per '\r', as ArduPilot */
        while ((n = rt_device_read(slcan_dev, 0, buf, sizeof(buf))) > 0) {
            for (rt_size_t i = 0; i < n; i++) {
                uint8_t c = buf[i];

                if (c >= 32 && c <= 126) {
                    if (pos < SLCAN_CMD_MAX) {
                        cmd[pos++] = (char)c;
                    } else {
                        pos = 0; /* too long, dropped */
                    }
                } else if (c == '\r') {
                    cmd[pos] = '\0';
                    process_command(cmd, pos);
                    pos = 0;
                } else if (c == 8 || c == 127) {
                    if (pos > 0) {
                        pos--;
                    }
                } else {
                    pos = 0; /* e.g. '\n', Ctrl+C: drop the command */
                }
            }
        }

        /* text to the host; if it does not read for a while (e.g. the tool
         * was closed without 'C'), the channel is closed */
        while ((n = out_get(chunk, sizeof(chunk))) > 0) {
            if (rt_device_write(slcan_dev, 0, chunk, n) == n) {
                last_write_ok_ms = systime_now_ms();
            } else if (open_bus != DRONECAN_SLCAN_NO_BUS && systime_now_ms() - last_write_ok_ms > SLCAN_HOST_TIMEOUT_MS) {
                open_bus = DRONECAN_SLCAN_NO_BUS;
                out_reset();
            }
        }
        if (open_bus == DRONECAN_SLCAN_NO_BUS) {
            last_write_ok_ms = systime_now_ms();
        }
    }
}

fmt_err_t dronecan_slcan_init(const char* dev_name)
{
    rt_thread_t tid;

    slcan_dev = rt_device_find(dev_name);
    if (slcan_dev == NULL) {
        return FMT_ENOTHANDLE;
    }
    if (rt_event_init(&slcan_event, "slcan", RT_IPC_FLAG_FIFO) != RT_EOK) {
        return FMT_ERROR;
    }
    if (rt_device_open(slcan_dev, RT_DEVICE_OFLAG_RDWR) != RT_EOK) {
        return FMT_ERROR;
    }
    rt_device_set_rx_indicate(slcan_dev, slcan_rx_ind);

    tid = rt_thread_create("slcan", slcan_entry, RT_NULL, SLCAN_STACK_SIZE, SLCAN_THREAD_PRIO, 5);
    if (tid == NULL) {
        return FMT_ENOMEM;
    }

    return rt_thread_startup(tid) == RT_EOK ? FMT_EOK : FMT_ERROR;
}
