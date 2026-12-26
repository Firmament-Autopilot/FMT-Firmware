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
 * DroneCAN GNSS receiver: uavcan.equipment.gnss.Fix2 (position, velocity,
 * accuracy) and uavcan.equipment.gnss.Auxiliary (DOP).
 *
 * The device is registered at once, so a receiver can be plugged in later.
 * The first node that sends a Fix2 is used; if it is silent for
 * DRONECAN_NODE_OFFLINE_TIMEOUT_MS another one can take over. The Auxiliary
 * is only taken from the same node. A fix is read once, so the sensor hub
 * publishes at the rate of the receiver.
 */

#include <firmament.h>

#include "driver/gps/gps_dronecan.h"
#include "hal/gps/gps.h"
#include "module/dronecan/dronecan.h"
#include "uavcan.equipment.gnss.Auxiliary.h"
#include "uavcan.equipment.gnss.Fix2.h"

/* gps_report_t.fix_type, as the u-blox driver */
#define FIX_TYPE_NONE      0
#define FIX_TYPE_2D        2
#define FIX_TYPE_3D        3
#define FIX_TYPE_RTK_FLOAT 5
#define FIX_TYPE_RTK_FIXED 6

/* reported (m, m/s) when the node does not know its accuracy. 0 would be a
 * perfect one for the INS, which weights the GPS with it */
#define SIGMA_UNKNOWN      100.0f

static struct {
    gps_report_t report;
    bool fresh;
    bool locked;
    uint8_t node_id;
    uint32_t last_ms;
} gps_state;

static uint8_t fix_type(const struct uavcan_equipment_gnss_Fix2* msg)
{
    switch (msg->status) {
    case UAVCAN_EQUIPMENT_GNSS_FIX2_STATUS_3D_FIX:
        if (msg->mode == UAVCAN_EQUIPMENT_GNSS_FIX2_MODE_RTK) {
            return msg->sub_mode == UAVCAN_EQUIPMENT_GNSS_FIX2_SUB_MODE_RTK_FIXED ? FIX_TYPE_RTK_FIXED : FIX_TYPE_RTK_FLOAT;
        }
        return FIX_TYPE_3D;
    case UAVCAN_EQUIPMENT_GNSS_FIX2_STATUS_2D_FIX:
        return FIX_TYPE_2D;
    default:
        /* no fix or time only */
        return FIX_TYPE_NONE;
    }
}

/* the first one is used if the node only gives one value for all axes */
static float covariance_sigma(const struct uavcan_equipment_gnss_Fix2* msg, uint8_t idx)
{
    float var;

    if (msg->covariance.len == 0) {
        return SIGMA_UNKNOWN;
    }
    var = msg->covariance.data[idx < msg->covariance.len ? idx : 0];

    /* AP_Periph sends NaN for an unknown one, it is not > 0 */
    return var > 0.0f ? sqrtf(var) : SIGMA_UNKNOWN;
}

/* nearest, the 1e-8 degrees can be negative */
static int32_t deg_1e8_to_1e7(int64_t deg_1e8)
{
    return (int32_t)((deg_1e8 + (deg_1e8 >= 0 ? 5 : -5)) / 10);
}

/* true when the transfer is from the node that is used, false to drop it */
static bool accept_node(uint8_t node_id, uint32_t now, bool may_take_over)
{
    if (gps_state.locked && now - gps_state.last_ms > DRONECAN_NODE_OFFLINE_TIMEOUT_MS) {
        gps_state.locked = false;
    }
    if (gps_state.locked) {
        return node_id == gps_state.node_id;
    }
    if (!may_take_over) {
        return false;
    }
    gps_state.locked = true;
    gps_state.node_id = node_id;

    return true;
}

static void handle_fix2(CanardRxTransfer* transfer)
{
    static struct uavcan_equipment_gnss_Fix2 msg;
    uint32_t now = systime_now_ms();
    gps_report_t* r = &gps_state.report;
    rt_base_t level;
    float vn, ve;

    if (uavcan_equipment_gnss_Fix2_decode(transfer, &msg)) {
        return;
    }
    if (!accept_node(transfer->source_node_id, now, true)) {
        return;
    }
    vn = msg.ned_velocity[0];
    ve = msg.ned_velocity[1];

    level = rt_hw_interrupt_disable();
    gps_state.last_ms = now;

    r->fix_type = fix_type(&msg);
    r->lat = deg_1e8_to_1e7(msg.latitude_deg_1e8);
    r->lon = deg_1e8_to_1e7(msg.longitude_deg_1e8);
    r->alt = msg.height_msl_mm;
    r->alt_ellipsoid = (uint32_t)msg.height_ellipsoid_mm;
    r->satellites_used = msg.sats_used;

    r->vel_n_m_s = vn;
    r->vel_e_m_s = ve;
    r->vel_d_m_s = msg.ned_velocity[2];
    r->vel_m_s = sqrtf(vn * vn + ve * ve);
    r->cog_rad = atan2f(ve, vn);
    r->c_variance_rad = 2 * PI;
    r->vel_ned_valid = r->fix_type >= FIX_TYPE_2D;

    /* covariance of 6: position N, E, D then velocity N, E, D (m^2, m^2/s^2),
     * as AP_Periph sends it */
    r->eph = covariance_sigma(&msg, 0);
    r->epv = covariance_sigma(&msg, 2);
    r->s_variance_m_s = covariance_sigma(&msg, 3);

    /* GPS time in us, truncated as by the u-blox driver */
    r->time_gps_usec = (uint32_t)msg.gnss_timestamp.usec;

    r->timestamp_position = now;
    r->timestamp_velocity = now;
    r->timestamp_variance = now;
    r->timestamp_time = now;

    gps_state.fresh = true;
    rt_hw_interrupt_enable(level);
}

static void handle_auxiliary(CanardRxTransfer* transfer)
{
    struct uavcan_equipment_gnss_Auxiliary msg;
    gps_report_t* r = &gps_state.report;
    rt_base_t level;

    if (uavcan_equipment_gnss_Auxiliary_decode(transfer, &msg)) {
        return;
    }
    if (!accept_node(transfer->source_node_id, systime_now_ms(), false)) {
        return;
    }

    level = rt_hw_interrupt_disable();
    r->hdop = msg.hdop;
    r->vdop = msg.vdop;
    r->tdop = msg.tdop;
    r->ndop = msg.ndop;
    r->edop = msg.edop;
    rt_hw_interrupt_enable(level);
}

static rt_err_t gps_dronecan_control(gps_dev_t gps_dev, int cmd, void* arg)
{
    switch (cmd) {
    case GPS_CMD_CHECK_READY:
        if (arg == NULL) {
            return RT_EINVAL;
        }
        *(uint8_t*)arg = gps_state.fresh ? 1 : 0;
        return RT_EOK;
    case GPS_CMD_INIT:
    case GPS_CMD_OPEN:
    case GPS_CMD_CLOSE:
        return RT_EOK;
    default:
        return RT_EINVAL;
    }
}

static rt_size_t gps_dronecan_read(gps_dev_t gps_dev, gps_report_t* report)
{
    rt_base_t level;
    bool fresh;

    level = rt_hw_interrupt_disable();
    fresh = gps_state.fresh;
    if (fresh) {
        *report = gps_state.report;
        gps_state.fresh = false;
    }
    rt_hw_interrupt_enable(level);

    return fresh ? sizeof(gps_report_t) : 0;
}

static const struct gps_ops __gps_ops = {
    .gps_control = gps_dronecan_control,
    .gps_read = gps_dronecan_read,
};

rt_err_t drv_gps_dronecan_init(const char* gps_device_name)
{
    static struct gps_device gps_dev = {
        .ops = &__gps_ops,
    };

    if (!dronecan_is_initialized()) {
        return RT_ERROR;
    }

    RT_TRY(dronecan_subscribe(UAVCAN_EQUIPMENT_GNSS_FIX2_ID, UAVCAN_EQUIPMENT_GNSS_FIX2_SIGNATURE, handle_fix2));
    RT_TRY(dronecan_subscribe(UAVCAN_EQUIPMENT_GNSS_AUXILIARY_ID,
                              UAVCAN_EQUIPMENT_GNSS_AUXILIARY_SIGNATURE,
                              handle_auxiliary));

    return hal_gps_register(&gps_dev, gps_device_name, RT_DEVICE_FLAG_RDWR, RT_NULL);
}
