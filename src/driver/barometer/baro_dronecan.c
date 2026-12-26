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
 * DroneCAN barometer: uavcan.equipment.air_data.StaticPressure (Pa) and
 * StaticTemperature (K). The first node that sends a pressure is used; if
 * it is silent for DRONECAN_NODE_OFFLINE_TIMEOUT_MS another one can take
 * over. The temperature is only taken from the same node. A sample is
 * reported once, so the sensor hub publishes at the rate of the node.
 */

#include <firmament.h>

#include "driver/barometer/baro_dronecan.h"
#include "hal/barometer/barometer.h"
#include "module/dronecan/dronecan.h"
#include "uavcan.equipment.air_data.StaticPressure.h"
#include "uavcan.equipment.air_data.StaticTemperature.h"

#define KELVIN_OFFSET 273.15f

static struct {
    float pressure_pa;
    float temperature_deg;
    uint32_t timestamp_ms;
    bool fresh;
    bool locked;
    uint8_t node_id;
} baro_state;

static void handle_pressure(CanardRxTransfer* transfer)
{
    struct uavcan_equipment_air_data_StaticPressure msg;
    uint32_t now = systime_now_ms();
    rt_base_t level;

    if (uavcan_equipment_air_data_StaticPressure_decode(transfer, &msg)) {
        return;
    }

    if (baro_state.locked && now - baro_state.timestamp_ms > DRONECAN_NODE_OFFLINE_TIMEOUT_MS) {
        baro_state.locked = false;
    }
    if (baro_state.locked && transfer->source_node_id != baro_state.node_id) {
        return;
    }

    level = rt_hw_interrupt_disable();
    baro_state.locked = true;
    baro_state.node_id = transfer->source_node_id;
    baro_state.pressure_pa = msg.static_pressure;
    baro_state.timestamp_ms = now;
    baro_state.fresh = true;
    rt_hw_interrupt_enable(level);
}

static void handle_temperature(CanardRxTransfer* transfer)
{
    struct uavcan_equipment_air_data_StaticTemperature msg;

    if (!baro_state.locked || transfer->source_node_id != baro_state.node_id) {
        return;
    }
    if (uavcan_equipment_air_data_StaticTemperature_decode(transfer, &msg)) {
        return;
    }

    baro_state.temperature_deg = msg.static_temperature - KELVIN_OFFSET;
}

static rt_err_t baro_dronecan_control(baro_dev_t dev, int cmd, void* arg)
{
    switch (cmd) {
    case BARO_CMD_CHECK_READY:
        *(uint8_t*)arg = baro_state.fresh ? 1 : 0;
        break;
    default:
        break;
    }

    return RT_EOK;
}

static rt_size_t baro_dronecan_read(baro_dev_t dev, baro_report_t* report)
{
    rt_base_t level;
    bool fresh;

    level = rt_hw_interrupt_disable();
    fresh = baro_state.fresh;
    report->pressure_Pa = baro_state.pressure_pa;
    report->temperature_deg = baro_state.temperature_deg;
    report->timestamp_ms = baro_state.timestamp_ms;
    baro_state.fresh = false;
    rt_hw_interrupt_enable(level);

    if (!fresh) {
        return 0;
    }

    /* international barometric formula, as the other baro drivers */
    report->altitude_m = 44330.0f * (1.0f - powf(report->pressure_Pa / 101325.0f, 1.0f / 5.255f));

    return sizeof(baro_report_t);
}

static struct baro_ops _baro_ops = {
    .baro_control = baro_dronecan_control,
    .baro_read = baro_dronecan_read,
};

rt_err_t drv_baro_dronecan_init(const char* baro_device_name)
{
    static struct baro_device baro_dev = {
        .ops = &_baro_ops,
        .bus_type = BARO_CAN_BUS_TYPE,
    };

    if (!dronecan_is_initialized()) {
        return RT_ERROR;
    }

    RT_TRY(dronecan_subscribe(UAVCAN_EQUIPMENT_AIR_DATA_STATICPRESSURE_ID,
                              UAVCAN_EQUIPMENT_AIR_DATA_STATICPRESSURE_SIGNATURE,
                              handle_pressure));
    RT_TRY(dronecan_subscribe(UAVCAN_EQUIPMENT_AIR_DATA_STATICTEMPERATURE_ID,
                              UAVCAN_EQUIPMENT_AIR_DATA_STATICTEMPERATURE_SIGNATURE,
                              handle_temperature));

    return hal_baro_register(&baro_dev, baro_device_name, RT_DEVICE_FLAG_RDWR, RT_NULL);
}
