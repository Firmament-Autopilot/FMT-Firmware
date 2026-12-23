/******************************************************************************
 * Copyright The Firmament Authors. All Rights Reserved.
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

#ifndef DRONECAN_CONFIG_H__
#define DRONECAN_CONFIG_H__

#include <firmament.h>
#include <stdbool.h>

#include "module/toml/toml.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * [dronecan]
 *     device = "can1"     # can device, or ["can1", "can2"] for redundant
 *                         # buses; the section enables DroneCAN
 *     node-id = 10        # node id of this node
 *     dna-server = true   # dynamic node id allocation server
 *     time-sync = true    # GlobalTimeSync master
 *     mag = false         # DroneCAN compass: false, "primary" or "backup"
 *     baro = false        # DroneCAN barometer, the same
 *     gps = false         # DroneCAN GNSS receiver, the same
 *     rgb = true          # DroneCAN RGB LEDs show the vehicle status
 *
 * "primary" (or true) is used before the on-board sensor / the [gnss] receiver,
 * "backup" when that one is lost.
 *
 * Only parsed here, the bsp decides what to do with it. One that has no backup
 * uses the DroneCAN sensor instead of the other one for both.
 */
#define DRONECAN_CONFIG_MAX_DEVICE 2

#define DRONECAN_SENSOR_OFF        0
#define DRONECAN_SENSOR_PRIMARY    1
#define DRONECAN_SENSOR_BACKUP     2

typedef struct {
    bool enable;
    char* device[DRONECAN_CONFIG_MAX_DEVICE];
    uint8_t device_num;
    uint8_t node_id;
    bool dna_server;
    bool time_sync;
    uint8_t mag; /* DRONECAN_SENSOR_xxx */
    uint8_t baro;
    uint8_t gps;
    bool rgb;
} dronecan_config;

fmt_err_t dronecan_toml_config(toml_table_t* table);
const dronecan_config* dronecan_get_config(void);

#ifdef __cplusplus
}
#endif

#endif
