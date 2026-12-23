/******************************************************************************
 * Copyright 2026 The Firmament Authors. All Rights Reserved.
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

/*
 * DroneCAN ESC output: an actuator device (protocol "dronecan") that sends
 * the channel values as uavcan.equipment.esc.RawCommand. Channel n is ESC
 * index n-1, the command array is as long as the highest channel written.
 * 1000..2000 us is mapped to 0..8191, so the 1000 us disarmed value stops
 * the motors. Commands are sent at most at the configured rate and only
 * while the device is enabled; the ESCs stop on their own timeout when the
 * commands stop.
 *
 * The commands sent are logged (mlog DroneCAN_ESC, the first ESC_LOG_CHAN
 * ESCs).
 */

#include <firmament.h>

#include "driver/actuator/esc_dronecan.h"
#include "hal/actuator/actuator.h"
#include "module/dronecan/dronecan.h"
#include "module/log/mlog.h"
#include "uavcan.equipment.esc.RawCommand.h"

#define ESC_MAX_CHAN     16
#define ESC_DEFAULT_RATE 400
#define ESC_MAX_RATE     1000
#define ESC_PWM_MIN      1000
#define ESC_PWM_MAX      2000
#define ESC_RAW_MAX      8191
#define ESC_LOG_CHAN     8

typedef struct __attribute__((packed)) {
    uint32_t timestamp;
    uint8_t esc_num;
    int16_t cmd[ESC_LOG_CHAN];
} esc_log_t;

static mlog_elem_t DroneCAN_ESC_Elems[] = {
    MLOG_ELEMENT(timestamp, MLOG_UINT32),
    MLOG_ELEMENT(esc_num, MLOG_UINT8),
    MLOG_ELEMENT_VEC(cmd, MLOG_INT16, ESC_LOG_CHAN),
};
MLOG_BUS_DEFINE(DroneCAN_ESC, DroneCAN_ESC_Elems);

static int esc_log_id = -1;

static uint16_t esc_value[ESC_MAX_CHAN];
static uint8_t esc_num;
static bool esc_enabled;
static uint32_t send_period_us = 1000000 / ESC_DEFAULT_RATE;
static uint64_t next_send_us;

static void send_raw_command(void)
{
    static uint8_t buffer[UAVCAN_EQUIPMENT_ESC_RAWCOMMAND_MAX_SIZE];
    static struct uavcan_equipment_esc_RawCommand msg;
    static uint8_t transfer_id;

    msg.cmd.len = esc_num;
    for (uint8_t i = 0; i < esc_num; i++) {
        uint32_t v = esc_value[i] > ESC_PWM_MIN ? esc_value[i] - ESC_PWM_MIN : 0;
        msg.cmd.data[i] = (int16_t)(v * ESC_RAW_MAX / (ESC_PWM_MAX - ESC_PWM_MIN));
    }

    uint16_t len = uavcan_equipment_esc_RawCommand_encode(&msg, buffer);

    dronecan_broadcast(UAVCAN_EQUIPMENT_ESC_RAWCOMMAND_SIGNATURE,
                       UAVCAN_EQUIPMENT_ESC_RAWCOMMAND_ID,
                       &transfer_id,
                       CANARD_TRANSFER_PRIORITY_HIGH,
                       buffer,
                       len);

    if (esc_log_id >= 0) {
        esc_log_t log = { .timestamp = systime_now_ms(), .esc_num = esc_num };

        for (uint8_t i = 0; i < ESC_LOG_CHAN && i < esc_num; i++) {
            log.cmd[i] = msg.cmd.data[i];
        }
        mlog_push_msg((uint8_t*)&log, esc_log_id, sizeof(log));
    }
}

static rt_err_t esc_config(actuator_dev_t dev, const struct actuator_configure* cfg)
{
    uint16_t rate = cfg->dronecan_config.rate;

    if (rate == 0 || rate > ESC_MAX_RATE) {
        return RT_EINVAL;
    }
    send_period_us = 1000000 / rate;
    dev->config = *cfg;

    return RT_EOK;
}

static rt_err_t esc_control(actuator_dev_t dev, int cmd, void* arg)
{
    switch (cmd) {
    case ACT_CMD_CHANNEL_ENABLE:
        for (uint8_t i = 0; i < ESC_MAX_CHAN; i++) {
            esc_value[i] = ESC_PWM_MIN;
        }
        esc_enabled = true;
        break;
    case ACT_CMD_CHANNEL_DISABLE:
        esc_enabled = false;
        break;
    case ACT_CMD_SET_PROTOCOL:
        return (*(int*)arg == ACT_PROTOCOL_DRONECAN) ? RT_EOK : RT_EINVAL;
    default:
        return RT_EINVAL;
    }

    return RT_EOK;
}

static rt_size_t esc_read(actuator_dev_t dev, rt_uint16_t chan_sel, rt_uint16_t* chan_val, rt_size_t size)
{
    rt_uint16_t* index = chan_val;

    for (uint8_t i = 0; i < ESC_MAX_CHAN; i++) {
        if (chan_sel & (1 << i)) {
            *(index++) = esc_value[i];
        }
    }

    return size;
}

static rt_size_t esc_write(actuator_dev_t dev, rt_uint16_t chan_sel, const rt_uint16_t* chan_val, rt_size_t size)
{
    const rt_uint16_t* index = chan_val;
    uint64_t now;

    for (uint8_t i = 0; i < ESC_MAX_CHAN; i++) {
        if (chan_sel & (1 << i)) {
            esc_value[i] = *(index++);
            if (i + 1 > esc_num) {
                esc_num = i + 1;
            }
        }
    }

    now = systime_now_us();
    if (esc_enabled && (int64_t)(now - next_send_us) >= 0) {
        /* keep the average rate if the writes are not in step with it */
        next_send_us += send_period_us;
        if ((int64_t)(now - next_send_us) >= 0) {
            next_send_us = now + send_period_us;
        }
        send_raw_command();
    }

    return size;
}

const static struct actuator_ops __act_ops = {
    .act_config = esc_config,
    .act_control = esc_control,
    .act_read = esc_read,
    .act_write = esc_write,
};

static struct actuator_device act_dev = {
    .chan_mask = 0xFFFF,
    .range = { ESC_PWM_MIN, ESC_PWM_MAX },
    .config = { .protocol = ACT_PROTOCOL_DRONECAN,
                .chan_num = ESC_MAX_CHAN,
                .dronecan_config = { .rate = ESC_DEFAULT_RATE } },
    .ops = &__act_ops,
};

rt_err_t drv_esc_dronecan_init(const char* device_name)
{
    /* the device can be registered before dronecan_init(), nothing is sent
     * until DroneCAN runs */
    esc_log_id = mlog_get_bus_id("DroneCAN_ESC");

    return hal_actuator_register(&act_dev, device_name, RT_DEVICE_FLAG_RDWR, NULL);
}
