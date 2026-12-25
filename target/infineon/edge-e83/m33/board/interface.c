/******************************************************************************
 * Copyright 2020 The Firmament Authors. All Rights Reserved.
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
#include "interface.h"
#include "debug.h"
#include "drv_rc.h"
#include "hal/actuator/actuator.h"
#include "../../drivers/e83_fmtio_protocol.h"
#include <stddef.h>
#include <string.h>

#define PWM_MIN_FREQ_HZ    (50U)
#define PWM_MAX_FREQ_HZ    (400U)
#define PWM_GROUP_CHAN_NUM (8U)

static struct IOPacket rx_pkt, tx_pkt;
static uint8_t _recv_sync = 0;
static rt_device_t ipc_dev;
static rt_mutex_t tx_lock;
static actuator_dev_t main_output;
static bool output_open;
static bool output_enabled;
static bool output_config_valid = true;
IO_RCConfig rc_config = {
    .protocol = 1,
    .sample_time = 0.05f,
};

static rt_uint8_t pwm_count_bits(rt_uint16_t mask)
{
    rt_uint8_t cnt = 0;

    for (rt_uint8_t i = 0; i < 16U; i++) {
        if ((mask & (rt_uint16_t)(1U << i)) != 0U) {
            cnt++;
        }
    }

    return cnt;
}

static fmt_err_t configure_output(int protocol, uint16_t rate)
{
    if ((protocol == ACT_PROTOCOL_PWM && (rate < PWM_MIN_FREQ_HZ || rate > PWM_MAX_FREQ_HZ))
        || (protocol == ACT_PROTOCOL_DSHOT && rate != 300U && rate != 600U)) {
        return FMT_EINVAL;
    }
    if (main_output->config.protocol != protocol
        && rt_device_control(&main_output->parent, ACT_CMD_SET_PROTOCOL, &protocol) != RT_EOK) {
        return FMT_ERROR;
    }
    struct actuator_configure cfg = main_output->config;
    if (protocol == ACT_PROTOCOL_DSHOT) {
        if (output_config_valid && cfg.dshot_config.speed == rate) {
            return FMT_EOK;
        }
        cfg.dshot_config.speed = rate;
    } else {
        cfg.pwm_config.pwm_freq = rate;
    }
    if (main_output->parent.flag & RT_DEVICE_FLAG_ACTIVATED) {
        return main_output->ops->act_config(main_output, &cfg) == RT_EOK ? FMT_EOK : FMT_ERROR;
    }
    main_output->config = cfg;
    return FMT_EOK;
}

static fmt_err_t control_output(int protocol, uint16_t enable)
{
    if (enable > 1U || main_output->config.protocol != protocol || (enable && !output_config_valid)) {
        return FMT_EINVAL;
    }

    rt_err_t result = RT_EOK;
    if (enable && !output_open) {
        result = rt_device_open(&main_output->parent, RT_DEVICE_OFLAG_RDWR);
        output_open = result == RT_EOK;
    } else if (output_open && (!enable || !output_enabled || protocol == ACT_PROTOCOL_DSHOT)) {
        int cmd = enable ? ACT_CMD_CHANNEL_ENABLE : ACT_CMD_CHANNEL_DISABLE;
        result = rt_device_control(&main_output->parent, cmd, NULL);
    }
    output_enabled = enable && result == RT_EOK;
    return result == RT_EOK ? FMT_EOK : FMT_ERROR;
}

static fmt_err_t handle_output_command(const struct IOPacket* pkt)
{
    bool configure = pkt->code == IO_CODE_CONFIG_DSHOT || pkt->code == IO_CODE_CONFIG_ACTUATOR;
    bool dshot = pkt->code == IO_CODE_CONFIG_DSHOT || pkt->code == IO_CODE_CTRL_DSHOT;
    int protocol = dshot ? ACT_PROTOCOL_DSHOT : ACT_PROTOCOL_PWM;
    bool acknowledge = pkt->len == sizeof(e83_output_request_t);
    e83_output_request_t request = { 0 };
    if (!acknowledge && pkt->len != (configure ? sizeof(uint16_t) : sizeof(uint8_t))) {
        return FMT_EINVAL;
    }
    memcpy(&request, pkt->data, pkt->len);

    fmt_err_t result;
    if (configure) {
        result = configure_output(protocol, request.value);
        /* Validate the initial hardware setup before acknowledging it. The
         * separate control request still owns opening/enabling the outputs. */
        if (acknowledge && result == FMT_EOK && rt_device_init(&main_output->parent) != RT_EOK) {
            result = FMT_ERROR;
        }
        output_config_valid = result == FMT_EOK;
        if (!output_config_valid) {
            if (output_open) {
                rt_device_control(&main_output->parent, ACT_CMD_CHANNEL_DISABLE, NULL);
            }
            output_enabled = false;
        }
    } else {
        result = control_output(protocol, request.value);
    }

    if (acknowledge) {
        e83_output_ack_t ack = { .sequence = request.sequence, .command = pkt->code, .result = result };
        if (send_io_cmd(E83_IO_CODE_OUTPUT_ACK, &ack, sizeof(ack)) != FMT_EOK) {
            if (!configure && request.value == 1U && result == FMT_EOK) {
                control_output(protocol, 0U);
            }
            return FMT_EIO;
        }
    } else if (result != FMT_EOK) {
        debug("main_out: output command rejected\n");
    }
    return result;
}

uint16_t fmt_get_rc_proto(void)
{
    return rc_config.protocol;
}

uint8_t rc_signal_ready(void)
{
    static uint32_t prev_time = 0;
    uint32_t time = systime_now_ms();

    if (rc_config.sample_time <= 0) {
        /* inherit sample time */
        return 1;
    }

    if (time - prev_time >= (uint32_t)(rc_config.sample_time * 1e3f + 0.5f)) {
        prev_time = time;
        return 1;
    }

    return 0;
}

fmt_err_t send_io_cmd(uint8_t code, void* data, uint16_t len)
{
    fmt_err_t ret = FMT_ERROR;

    if (ipc_dev == RT_NULL || tx_lock == RT_NULL) {
        return ret;
    }

    if (rt_mutex_take(tx_lock, RT_WAITING_FOREVER) != RT_EOK) {
        return ret;
    }

    if (set_io_pkt(&tx_pkt, code, data, len) == FMT_EOK) {
        rt_size_t pkt_size = PKT_SIZE(&tx_pkt);
        rt_size_t wb = rt_device_write(ipc_dev, RT_WAITING_FOREVER, (void*)&tx_pkt, pkt_size);

        if (wb == pkt_size) {
            ret = FMT_EOK;
        }
    }

    rt_mutex_release(tx_lock);
    return ret;
}

uint8_t sync_finish(void)
{
    return _recv_sync;
}

fmt_err_t handle_rx_packet(struct IOPacket* pkt)
{
    fmt_err_t ret = FMT_EOK;
    uint8_t crc = pkt->crc;

    pkt->crc = 0;
    if (crc != crc_packet(pkt)) {
        return FMT_EINVAL;
    }

    switch (pkt->code) {
    case IO_CODE_SYNC: {
        _recv_sync = 1;
    } break;

    case IO_CODE_REBOOT: {
        if (pkt->len < sizeof(uint16_t)) {
            ret = FMT_EINVAL;
            break;
        }

        uint16_t* magic = (uint16_t*)pkt->data;
        if (*magic == IO_REBOOT_MAGIC) {
            /* reboot the system */
            rt_hw_cpu_reset();
        } else {
            ret = FMT_EINVAL;
        }
    } break;

    case IO_CODE_W_DSHOT:
    case IO_CODE_W_ACTUATOR: {
        uint16_t chan_mask;
        uint16_t values[PWM_GROUP_CHAN_NUM];
        int protocol = pkt->code == IO_CODE_W_DSHOT ? ACT_PROTOCOL_DSHOT : ACT_PROTOCOL_PWM;
        if (!output_enabled || main_output->config.protocol != protocol || pkt->len < sizeof(chan_mask)) {
            ret = FMT_EINVAL;
            break;
        }
        memcpy(&chan_mask, pkt->data, sizeof(chan_mask));
        unsigned count = pwm_count_bits(chan_mask);
        if (!chan_mask || (chan_mask & ~main_output->chan_mask) || count > PWM_GROUP_CHAN_NUM
            || pkt->len != sizeof(chan_mask) + count * sizeof(values[0])) {
            ret = FMT_EINVAL;
            break;
        }
        memcpy(values, pkt->data + sizeof(chan_mask), count * sizeof(values[0]));
        ret = rt_device_write(&main_output->parent, chan_mask, values, count) == count ? FMT_EOK : FMT_ERROR;
    } break;

    case IO_CODE_CTRL_DSHOT:
    case IO_CODE_CTRL_ACTUATOR:
    case IO_CODE_CONFIG_DSHOT:
    case IO_CODE_CONFIG_ACTUATOR:
        ret = handle_output_command(pkt);
        break;

    case IO_CODE_CONFIG_RC: {
        if (pkt->len != sizeof(IO_RCConfig)) {
            ret = FMT_EINVAL;
            break;
        }
        IO_RCConfig new_config = *((IO_RCConfig*)pkt->data);
        if (new_config.protocol == 1) {
            if (rc_config.protocol != new_config.protocol && ppm_lowlevel_deinit() != RT_EOK) {
                ret = FMT_ERROR;
                break;
            }
            if (rc_sbus_init() != RT_EOK) {
                ret = FMT_ERROR;
                break;
            }
        } else if (new_config.protocol == 2) {
            if (rc_config.protocol != new_config.protocol && rc_sbus_deinit() != RT_EOK) {
                ret = FMT_ERROR;
                break;
            }
            if (drv_rc_thread_start() != RT_EOK) {
                ret = FMT_ERROR;
                break;
            }
        } else {
            debug("invalid rc protocol:%d\n", new_config.protocol);
            return FMT_EINVAL;
        }

        rc_config = new_config;
    } break;

    case IO_CODE_DBG_TEXT: {
        if (pkt->len == sizeof(e83_output_capability_request_t)) {
            e83_output_capability_request_t request;
            memcpy(&request, pkt->data, sizeof(request));
            if (memcmp(request.signature, E83_IO_CAPABILITY_SIGNATURE, sizeof(request.signature)) == 0) {
                e83_output_ack_t ack = {
                    .sequence = request.sequence,
                    .command = E83_IO_CAPABILITY_COMMAND,
                    .result = FMT_EOK
                };
                ret = send_io_cmd(E83_IO_CODE_OUTPUT_ACK, &ack, sizeof(ack));
                break;
            }
        }
        char recv_str[IO_BUFFER_SIZE];
        size_t copy_len = pkt->len;

        if (copy_len >= IO_BUFFER_SIZE) {
            copy_len = IO_BUFFER_SIZE - 1U;
        }

        strncpy(recv_str, (char*)pkt->data, copy_len);
        recv_str[copy_len] = '\0';

        if (strcmp("hello", recv_str) == 0) {
            /* say hello to FMU */
            debug("Hello, this is FMT IO!\n");
        }
    } break;

    default:
        ret = FMT_EINVAL;
        break;
    }

    return ret;
}

void interface_listen(void)
{
    uint8_t c;
    /* Wake on the first IPC byte so consecutive motor updates do not bunch
     * up behind a polling delay. Keep servicing RC and sync every idle tick. */
    rt_tick_t timeout = rt_tick_from_millisecond(1);
    while (rt_device_read(ipc_dev, timeout, &c, 1) == 1) {
        timeout = RT_WAITING_NO;
        if (io_parse_char(&rx_pkt, c) == FMT_EOK) {
            handle_rx_packet(&rx_pkt);
        }
    }
}

fmt_err_t interface_init(void)
{
    init_io_pkt(&rx_pkt);
    init_io_pkt(&tx_pkt);

    main_output = (actuator_dev_t)rt_device_find("main_out");
    if (main_output == RT_NULL) {
        return FMT_ERROR;
    }

    ipc_dev = rt_device_find("ipc0_dev");
    if (ipc_dev == RT_NULL) {
        return FMT_ERROR;
    }

    if (rt_device_open(ipc_dev, RT_DEVICE_OFLAG_RDWR) != RT_EOK) {
        return FMT_ERROR;
    }

    tx_lock = rt_mutex_create("io_pkt", RT_IPC_FLAG_FIFO);
    if (tx_lock == RT_NULL) {
        return FMT_ENOMEM;
    }

    return FMT_EOK;
}
