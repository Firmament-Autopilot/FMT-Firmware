/******************************************************************************
 * Copyright 2020-2021 The Firmament Authors. All Rights Reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *****************************************************************************/
#include "module/fmtio/fmtio.h"
#include "hal/actuator/actuator.h"
#include "hal/fmtio_dev/fmtio_dev.h"
#include "hal/rc/rc.h"
#include "hal/serial/serial.h"

#define EVENT_FMTIO_RX          (1) // 1 << 0

#define FMTIO_MOTOR_CHANNEL_NUM 8
#define FMTIO_RC_CHANNEL_NUM    16

/* default config for rc device */
#define RC_CONFIG_DEFAULT               \
    {                                   \
        1,         /* sbus */           \
            6,     /* 6 channel */      \
            0.05f, /* sample time */    \
            1000,  /* minimal 1000us */ \
            2000,  /* maximal 2000us */ \
    }

typedef struct {
    uint32_t timestamp_ms;
    uint16_t rc_chan_val[FMTIO_RC_CHANNEL_NUM];
} rc_data_t;

static struct IOPacket io_tx_pkt;
static struct IOPacket io_rx_pkt;
static struct IOPacket* io_tx_pkt_ptr = &io_tx_pkt;
static rt_device_t fmtio_dev;
static struct rt_event fmtio_event;
static rt_mutex_t tx_lock;
static rc_data_t rc_data;
static uint8_t rc_updated;
/* suspend io package transfer */
static uint8_t io_comm_suspend;
/* io default configuration */
#ifdef FMTIO_USING_DSHOT
    #define EVENT_FMTIO_SYNC (1U << 1)
static rt_mutex_t rx_lock;
#else
static IO_ActuatorConfig actuator_config = { .pwm_freq = 50 };
#endif
static IO_RCConfig rc_config = { .protocol = 1, .sample_time = 0.05 };

static rt_err_t rc_configure(rc_dev_t rc, struct rc_configure* cfg);
static rt_err_t rc_control(rc_dev_t rc, int cmd, void* arg);
static rt_uint16_t rc_read(rc_dev_t rc, rt_uint16_t chan_mask, rt_uint16_t* chan_val);
static rt_err_t pwm_config(actuator_dev_t dev, const struct actuator_configure* cfg);
static rt_err_t pwm_control(actuator_dev_t dev, int cmd, void* arg);
static rt_size_t pwm_read(actuator_dev_t dev, rt_uint16_t chan_sel, rt_uint16_t* chan_val, rt_size_t size);
static rt_size_t pwm_write(actuator_dev_t dev, rt_uint16_t chan_sel, const rt_uint16_t* chan_val, rt_size_t size);

const static struct rc_ops _rc_ops = {
    .rc_init = NULL,
    .rc_config = rc_configure,
    .rc_control = rc_control,
    .rc_read = rc_read,
};

static struct rc_device rc_dev = {
    .config = RC_CONFIG_DEFAULT,
    .ops = &_rc_ops
};

const static struct actuator_ops _act_ops = {
    .act_config = pwm_config,
    .act_control = pwm_control,
    .act_read = pwm_read,
    .act_write = pwm_write
};

static struct actuator_device act_dev = {
    .chan_mask = 0xFF,
    .range = { 1000, 2000 },
    .config = {
        .protocol = ACT_PROTOCOL_PWM,
        .chan_num = FMTIO_MOTOR_CHANNEL_NUM,
        .pwm_config = { .pwm_freq = 50 },
        .dshot_config = { 0 } },
    .ops = &_act_ops
};

static rt_err_t io_rx_ind(rt_device_t dev, rt_size_t size)
{
    /* wakeup thread to handle received data */
    return rt_event_send(&fmtio_event, EVENT_FMTIO_RX);
}

#ifdef FMTIO_USING_DSHOT
/* An acknowledged transaction owns the parser and the sender. Normal RX
 * polling needs only the parser, so it cannot displace a periodic write. */
static void lock_output_transaction(void)
{
    rt_mutex_take(rx_lock, RT_WAITING_FOREVER);
    rt_mutex_take(tx_lock, RT_WAITING_FOREVER);
}

static void unlock_output_transaction(void)
{
    rt_mutex_release(tx_lock);
    rt_mutex_release(rx_lock);
}
#else
static fmt_err_t io_actuator_config(IO_ActuatorConfig config)
{
    return send_io_cmd(IO_CODE_CONFIG_ACTUATOR, &config, sizeof(IO_ActuatorConfig));
}
#endif

static fmt_err_t io_rc_config(IO_RCConfig config)
{
    return send_io_cmd(IO_CODE_CONFIG_RC, &config, sizeof(IO_RCConfig));
}

static fmt_err_t io_default_config(void)
{
#ifdef FMTIO_USING_DSHOT
    lock_output_transaction();
    fmt_err_t result = fmtio_output_sync(&act_dev);
    unlock_output_transaction();
    fmt_err_t rc_result = io_rc_config(rc_config);
    return result == FMT_EOK ? rc_result : result;
#else
    FMT_TRY(io_actuator_config(actuator_config));
    FMT_TRY(io_rc_config(rc_config));
    return FMT_EOK;
#endif
}

static fmt_err_t handle_rc_pkt(struct IOPacket* pkt)
{
    uint16_t* index = (uint16_t*)pkt->data;

    rc_data.timestamp_ms = systime_now_ms();
    for (uint8_t i = 0; i < pkt->len / 2; i++) {
        rc_data.rc_chan_val[i] = *(index++);
    }

    rc_updated = 1;
    hal_rc_rx_ind(&rc_dev, pkt->len);

    return FMT_EOK;
}

static fmt_err_t local_rx_handler(struct IOPacket* pkt)
{
    uint8_t crc = pkt->crc;
    fmt_err_t ret = FMT_EOK;

    pkt->crc = 0;
    if (crc != crc_packet(pkt)) {
        return FMT_EINVAL;
    }

    switch (pkt->code) {
    case IO_CODE_SYNC: {
#ifdef FMTIO_USING_DSHOT
        /* A SYNC can arrive while an output request owns the parser. Defer
         * replay so it cannot start a second request inside the first one. */
        rt_event_send(&fmtio_event, EVENT_FMTIO_SYNC);
#else
        send_io_cmd(IO_CODE_SYNC, NULL, 0);
        ret = io_default_config();
#endif
    } break;

    case IO_CODE_RC_DATA: {
        ret = handle_rc_pkt(pkt);
    } break;

    case IO_CODE_DBG_TEXT: {
        console_printf("[IO]:");
        console_write((char*)pkt->data, pkt->len);
    } break;

    default:
#ifdef FMTIO_USING_DSHOT
        fmtio_output_rx(pkt);
#endif
        ret = FMT_ENOTHANDLE;
        break;
    }

    return ret;
}

#ifdef FMTIO_USING_DSHOT
/* The caller holds rx_lock. Use the normal parser even before fmtio_loop
 * starts, and defer nested SYNC requests until the transaction finishes. */
fmt_err_t fmtio_receive(rt_int32_t timeout)
{
    uint8_t c;
    if (io_comm_suspend || rt_device_read(fmtio_dev, timeout, &c, 1) != 1) {
        return FMT_ETIMEOUT;
    }
    if (io_parse_char(&io_rx_pkt, c) == FMT_EOK) {
        local_rx_handler(&io_rx_pkt);
    }
    return FMT_EOK;
}

static void handle_rx_packet(void)
{
    rt_mutex_take(rx_lock, RT_WAITING_FOREVER);
    while (fmtio_receive(RT_WAITING_NO) == FMT_EOK) {
    }
    rt_mutex_release(rx_lock);
}
#else
static fmt_err_t handle_rx_packet(void)
{
    uint8_t c;
    fmt_err_t ret = FMT_EOK;

    if (io_comm_suspend) {
        return FMT_EBUSY;
    }

    while (rt_device_read(fmtio_dev, 0, &c, 1)) {
        if (io_parse_char(&io_rx_pkt, c) == FMT_EOK) {
            ret = local_rx_handler(&io_rx_pkt);
        }
    }
    return ret;
}
#endif

static rt_err_t rc_configure(rc_dev_t rc, struct rc_configure* cfg)
{
    IO_RCConfig new_config = { .protocol = cfg->protocol, .sample_time = cfg->sample_time };

    if (rc_config.protocol == new_config.protocol
        && rc_config.sample_time == new_config.sample_time) {
        /* it's same configuration already */
        return RT_EOK;
    }

    if (io_rc_config(new_config) == FMT_EOK) {
        /* update default configuration */
        rc_config = new_config;
        /* update rc device configuration */
        rc->config = *cfg;
        return RT_EOK;
    } else {
        return RT_ERROR;
    }
}

static rt_err_t rc_control(rc_dev_t rc, int cmd, void* arg)
{
    switch (cmd) {
    case RC_CMD_CHECK_UPDATE: {
        *(uint8_t*)arg = rc_updated;
    } break;

    default:
        break;
    }

    return RT_EOK;
}

static rt_uint16_t rc_read(rc_dev_t rc, rt_uint16_t chan_mask, rt_uint16_t* chan_val)
{
    uint16_t* index = chan_val;
    uint16_t rb = 0;

    if (!rc_updated)
        return 0;

    for (uint8_t i = 0; i < FMTIO_RC_CHANNEL_NUM; i++) {
        if (chan_mask & (1 << i)) {
            *(index++) = rc_data.rc_chan_val[i];
            rb += 2;
        }
    }

    rc_updated = 0;

    return rb;
}

static rt_err_t pwm_config(actuator_dev_t dev, const struct actuator_configure* cfg)
{
#ifdef FMTIO_USING_DSHOT
    lock_output_transaction();
    fmt_err_t result = fmtio_output_configure(cfg);
    if (result == FMT_EOK) {
        dev->config = *cfg;
    }
    unlock_output_transaction();
    return result == FMT_EOK ? RT_EOK : RT_ERROR;
#else
    IO_ActuatorConfig new_config = { .pwm_freq = cfg->pwm_config.pwm_freq };

    if (actuator_config.pwm_freq == new_config.pwm_freq) {
        /* it's same configuration already */
        return RT_EOK;
    }

    if (io_actuator_config(new_config) != FMT_EOK) {
        return RT_ERROR;
    }

    /* update default configuration */
    actuator_config = new_config;
    /* update device configuration */
    dev->config = *cfg;

    return RT_EOK;
#endif
}

static rt_err_t pwm_control(actuator_dev_t dev, int cmd, void* arg)
{
    rt_err_t ret = RT_EOK;

    switch (cmd) {
#ifdef FMTIO_USING_DSHOT
    case ACT_CMD_SET_PROTOCOL: {
        if (!arg || (dev->parent.flag & RT_DEVICE_FLAG_ACTIVATED)) {
            return RT_EINVAL;
        }
        int protocol = *(int*)arg;
        if (protocol != ACT_PROTOCOL_PWM && protocol != ACT_PROTOCOL_DSHOT) {
            return RT_EINVAL;
        }
        dev->config.protocol = protocol;
        dev->config.dshot_config.speed = 300U;
        return RT_EOK;
    }
#endif
    case ACT_CMD_CHANNEL_ENABLE:
    case ACT_CMD_CHANNEL_DISABLE: {
        uint8_t enable = cmd == ACT_CMD_CHANNEL_ENABLE;
#ifdef FMTIO_USING_DSHOT
        lock_output_transaction();
        if (enable && !(dev->parent.flag & RT_DEVICE_FLAG_ACTIVATED)) {
            unlock_output_transaction();
            return RT_ERROR;
        }
        fmt_err_t err = fmtio_output_control(enable);
        unlock_output_transaction();
#else
        fmt_err_t err = send_io_cmd(IO_CODE_CTRL_ACTUATOR, &enable, sizeof(enable));
#endif
        ret = (err == FMT_EOK) ? RT_EOK : RT_ERROR;
    } break;

    default:
        ret = RT_EINVAL;
        break;
    }

    return ret;
}

static rt_size_t pwm_read(actuator_dev_t dev, rt_uint16_t chan_sel, rt_uint16_t* chan_val, rt_size_t size)
{
    return 0;
}

static rt_size_t pwm_write(actuator_dev_t dev, rt_uint16_t chan_sel, const rt_uint16_t* chan_val, rt_size_t size)
{
    uint16_t data[FMTIO_MOTOR_CHANNEL_NUM + 1];
    uint8_t chan_num = 0;

    for (int i = 0; i < 16; i++) {
        if (chan_sel & (1 << i)) {
            chan_num++;
        }
    }

    rt_size_t count = size;
    /* Older callers passed a full HAL buffer for all outputs. The HAL
     * masks the selection, so only the physical channels contain data. */
    if (chan_sel == dev->chan_mask && size == ACT_CHAN_NUM) {
        count = chan_num;
    }
    if (!chan_num || chan_num > FMTIO_MOTOR_CHANNEL_NUM || count != chan_num) {
        return 0;
    }
    /* construct io data: <chan_sel> [chan val1] [chan val2] ... */
    data[0] = chan_sel;
    memcpy(&data[1], chan_val, chan_num * sizeof(uint16_t));
    uint16_t len = (chan_num + 1U) * sizeof(uint16_t);
#ifdef FMTIO_USING_DSHOT
    /* A lost configuration ACK must never stall the flight thread. */
    if (rt_mutex_take(tx_lock, RT_WAITING_NO) != RT_EOK) {
        return 0;
    }
    fmt_err_t result = fmtio_output_write(&dev->config, data, len);
    rt_mutex_release(tx_lock);
#else
    fmt_err_t result = send_io_cmd(IO_CODE_W_ACTUATOR, data, len);
#endif
    return result == FMT_EOK ? size : 0;
}

/**
 * @brief Send command to io processor
 *
 * @param code command code
 * @param data command data
 * @param len data length
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t send_io_cmd(uint8_t code, void* data, uint16_t len)
{
    fmt_err_t ret = FMT_ERROR;

    if (io_comm_suspend) {
        return FMT_EBUSY;
    }

    rt_mutex_take(tx_lock, RT_WAITING_FOREVER);

    if (set_io_pkt(io_tx_pkt_ptr, code, data, len) == FMT_EOK) {
        rt_size_t w_size = PKT_SIZE(io_tx_pkt_ptr);
        if (rt_device_write(fmtio_dev, RT_WAITING_FOREVER, io_tx_pkt_ptr, w_size) == w_size) {
            ret = FMT_EOK;
        }
    }

    rt_mutex_release(tx_lock);

    return ret;
}

/**
 * @brief Suspend fmtio communication
 *
 * @param suspend 1: suspend 0: resume
 */
void fmtio_suspend_comm(uint8_t suspend)
{
    io_comm_suspend = suspend;

    if (suspend == 0) {
        /* wakeup thread to handle TX/RX event */
        rt_event_send(&fmtio_event, EVENT_FMTIO_RX);
    }
}

/**
 * @brief Get fmtio device
 *
 * @return rt_device_t fmtio handler
 */
rt_device_t fmtio_get_device(void)
{
    return fmtio_dev;
}

/**
 * @brief FMTIO main loop
 *
 */
void fmtio_loop(void)
{
    rt_err_t rt_err;
    rt_uint32_t recv_set = 0;
    rt_uint32_t wait_set = EVENT_FMTIO_RX;

#ifdef FMTIO_USING_DSHOT
    /* Startup already confirmed output configuration during device open. */
    wait_set |= EVENT_FMTIO_SYNC;
    io_rc_config(rc_config);
#else
    /* try to re-configure io at the beginning, this is needed in case that fmu's configuration has changed
     * and then reboot. */
    io_default_config();
#endif

    while (1) {
        /* wait event happen or timeout */
        rt_err = rt_event_recv(&fmtio_event, wait_set, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, 10, &recv_set);

        if (rt_err == RT_EOK) {
#ifdef FMTIO_USING_DSHOT
            /* M33 will request another sync if replay fails. */
            if ((recv_set & EVENT_FMTIO_SYNC) && io_default_config() == FMT_EOK) {
                send_io_cmd(IO_CODE_SYNC, NULL, 0);
            }
#endif
            if (recv_set & EVENT_FMTIO_RX) {
                handle_rx_packet();
            }
        } else if (rt_err == -RT_ETIMEOUT) {
            handle_rx_packet();
        } else {
            console_printf("fmtio event err:%ld\n", (long)rt_err);
        }
    }
}

/**
 * @brief Initialize fmtio module
 *
 * @param dev_name io device name
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t fmtio_init(const char* dev_name)
{
    rt_device_t io_dev = rt_device_find(dev_name);

    /* setup fmtio device */
    RT_CHECK(hal_fmtio_dev_register(io_dev, "fmtio_dev", io_dev->flag, RT_NULL));

    fmtio_dev = rt_device_find("fmtio_dev");
    RT_ASSERT(fmtio_dev != NULL);

    /* create event */
    RT_CHECK(rt_event_init(&fmtio_event, "fmtio", RT_IPC_FLAG_FIFO));

    /* Find best capacity for fmtio device */
    rt_uint16_t oflag = RT_DEVICE_OFLAG_RDWR;
    if (io_dev->flag & RT_DEVICE_FLAG_DMA_TX) {
        oflag |= RT_DEVICE_FLAG_DMA_TX;
    }
    if (io_dev->flag & RT_DEVICE_FLAG_DMA_RX) {
        oflag |= RT_DEVICE_FLAG_DMA_RX;
    } else {
        oflag |= RT_DEVICE_FLAG_INT_RX;
    }
    RT_CHECK(rt_device_open(fmtio_dev, oflag));

    RT_CHECK(rt_device_set_rx_indicate(fmtio_dev, io_rx_ind));

    /* init io tx lock */
    tx_lock = rt_mutex_create("io_tx", RT_IPC_FLAG_FIFO);
    RT_ASSERT(tx_lock != NULL);
#ifdef FMTIO_USING_DSHOT
    rx_lock = rt_mutex_create("io_rx", RT_IPC_FLAG_FIFO);
    RT_ASSERT(rx_lock != NULL);
#endif

    /* init io packet */
    init_io_pkt(&io_tx_pkt);
    init_io_pkt(&io_rx_pkt);

    /* register motor hal device */
    RT_CHECK(hal_actuator_register(&act_dev, "main_out", RT_DEVICE_FLAG_RDWR, NULL));

    /* register rc hal device */
    RT_CHECK(hal_rc_register(&rc_dev, "rc", RT_DEVICE_FLAG_RDWR, NULL));

    return FMT_EOK;
}
