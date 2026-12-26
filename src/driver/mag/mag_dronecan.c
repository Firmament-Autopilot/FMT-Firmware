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
 * DroneCAN compass: uavcan.equipment.ahrs.MagneticFieldStrength2 (and the
 * older MagneticFieldStrength), field in gauss in the frame of the node.
 *
 * The first node (and sensor id) that sends is used; if it is silent for
 * DRONECAN_NODE_OFFLINE_TIMEOUT_MS another one can take over. A read only
 * returns a sample once, so the sensor hub publishes at the rate of the
 * node. The rotation is left to the sensor hub (external device).
 */

#include <firmament.h>

#include "driver/mag/mag_dronecan.h"
#include "hal/mag/mag.h"
#include "module/dronecan/dronecan.h"
#include "uavcan.equipment.ahrs.MagneticFieldStrength.h"
#include "uavcan.equipment.ahrs.MagneticFieldStrength2.h"

/* the older message has no sensor id */
#define SENSOR_ID_NONE 0xFF

static struct {
    float field_ga[3];
    bool fresh;
    bool locked;
    uint8_t node_id;
    uint8_t sensor_id;
    uint32_t last_ms;
} mag_state;

static void update_field(uint8_t node_id, uint8_t sensor_id, const float field_ga[3])
{
    uint32_t now = systime_now_ms();
    rt_base_t level;

    if (mag_state.locked && now - mag_state.last_ms > DRONECAN_NODE_OFFLINE_TIMEOUT_MS) {
        mag_state.locked = false;
    }
    if (mag_state.locked && (node_id != mag_state.node_id || sensor_id != mag_state.sensor_id)) {
        return;
    }

    level = rt_hw_interrupt_disable();
    mag_state.locked = true;
    mag_state.node_id = node_id;
    mag_state.sensor_id = sensor_id;
    mag_state.last_ms = now;
    memcpy(mag_state.field_ga, field_ga, sizeof(mag_state.field_ga));
    mag_state.fresh = true;
    rt_hw_interrupt_enable(level);
}

static void handle_mag2(CanardRxTransfer* transfer)
{
    struct uavcan_equipment_ahrs_MagneticFieldStrength2 msg;

    if (uavcan_equipment_ahrs_MagneticFieldStrength2_decode(transfer, &msg)) {
        return;
    }
    update_field(transfer->source_node_id, msg.sensor_id, msg.magnetic_field_ga);
}

static void handle_mag(CanardRxTransfer* transfer)
{
    struct uavcan_equipment_ahrs_MagneticFieldStrength msg;

    if (uavcan_equipment_ahrs_MagneticFieldStrength_decode(transfer, &msg)) {
        return;
    }
    update_field(transfer->source_node_id, SENSOR_ID_NONE, msg.magnetic_field_ga);
}

static rt_size_t mag_dronecan_read(mag_dev_t mag, rt_off_t pos, void* data, rt_size_t size)
{
    rt_base_t level;
    bool fresh;

    if (data == RT_NULL || size < sizeof(mag_state.field_ga)) {
        return 0;
    }

    level = rt_hw_interrupt_disable();
    fresh = mag_state.fresh;
    if (fresh) {
        memcpy(data, mag_state.field_ga, sizeof(mag_state.field_ga));
        mag_state.fresh = false;
    }
    rt_hw_interrupt_enable(level);

    return fresh ? size : 0;
}

const static struct mag_ops __mag_ops = {
    .mag_config = NULL,
    .mag_control = NULL,
    .mag_read = mag_dronecan_read,
};

rt_err_t drv_mag_dronecan_init(const char* mag_device_name, uint32_t dev_flags)
{
    static struct mag_device mag_dev = {
        .ops = &__mag_ops,
        .config = { 0 },
        .bus_type = MAG_CAN_BUS_TYPE,
    };

    if (!dronecan_is_initialized()) {
        return RT_ERROR;
    }

    RT_TRY(dronecan_subscribe(UAVCAN_EQUIPMENT_AHRS_MAGNETICFIELDSTRENGTH2_ID,
                              UAVCAN_EQUIPMENT_AHRS_MAGNETICFIELDSTRENGTH2_SIGNATURE,
                              handle_mag2));
    RT_TRY(dronecan_subscribe(UAVCAN_EQUIPMENT_AHRS_MAGNETICFIELDSTRENGTH_ID,
                              UAVCAN_EQUIPMENT_AHRS_MAGNETICFIELDSTRENGTH_SIGNATURE,
                              handle_mag));

    return hal_mag_register(&mag_dev, mag_device_name, RT_DEVICE_FLAG_RDWR, (void*)dev_flags);
}
