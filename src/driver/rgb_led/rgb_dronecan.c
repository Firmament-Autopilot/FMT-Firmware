/******************************************************************************
 * Copyright 2022 The Firmament Authors. All Rights Reserved.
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
 * DroneCAN RGB LED: uavcan.equipment.indication.LightsCommand for light id 0,
 * as ArduPilot. The message is a broadcast, every LED node shows the color.
 * It is not acknowledged, so the caller should send the color again now and
 * then, for a node that starts later or missed it.
 */
#include <firmament.h>

#include "driver/rgb_led/rgb_dronecan.h"
#include "module/dronecan/dronecan.h"
#include "uavcan.equipment.indication.LightsCommand.h"

#define LIGHT_ID 0

/* 0..255 per color, can be called from any thread */
fmt_err_t rgb_dronecan_set_color(uint8_t red, uint8_t green, uint8_t blue)
{
    static uint8_t transfer_id;
    struct uavcan_equipment_indication_LightsCommand msg;
    uint8_t buffer[UAVCAN_EQUIPMENT_INDICATION_LIGHTSCOMMAND_MAX_SIZE];
    uint16_t len;

    memset(&msg, 0, sizeof(msg));
    msg.commands.len = 1;
    msg.commands.data[0].light_id = LIGHT_ID;
    /* RGB565 */
    msg.commands.data[0].color.red = red >> 3;
    msg.commands.data[0].color.green = green >> 2;
    msg.commands.data[0].color.blue = blue >> 3;

    len = uavcan_equipment_indication_LightsCommand_encode(&msg, buffer);

    if (dronecan_broadcast(UAVCAN_EQUIPMENT_INDICATION_LIGHTSCOMMAND_SIGNATURE,
                           UAVCAN_EQUIPMENT_INDICATION_LIGHTSCOMMAND_ID,
                           &transfer_id,
                           CANARD_TRANSFER_PRIORITY_LOW,
                           buffer,
                           len)
        <= 0) {
        return FMT_ERROR;
    }

    return FMT_EOK;
}
