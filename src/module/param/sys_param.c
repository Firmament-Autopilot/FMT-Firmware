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

#include <firmament.h>

#include "module/param/param.h"

/* define parameters */
static param_t __param_list[] = {
    /* Vehicle ID 
        0: Unknown
        1: Multicopter
        2: Fixwing
        3: VTOL
        4: Car
        5: Boat */
    PARAM_UINT8_RO(VEHICLE, VEHICLE),
    /* Airframe ID */
    PARAM_UINT8_RO(AIRFRAME, AIRFRAME),
    /* Simulation Mode */
    PARAM_UINT8_RO(SIM_MODE, SIM_MODE),
    /* Mavlink system ID */
    PARAM_UINT8(MAV_SYS_ID, 1),
    /* Mavlink component ID */
    PARAM_UINT8(MAV_COMP_ID, 1),
    /* Determines when to start and stop logging.
        0: disabled
        1: when armed until disarm
        2: from boot until disarm, next arm will restart logging
        3: from boot until shutdown  */
    PARAM_INT32(MLOG_MODE, 1),
    /* Endless mission mode, when mission complete,
        it will start from the first mission data again */
    PARAM_UINT8(LOOP_MISSION, 0),
    /* Send obc heartbeat signal to gcs */
    PARAM_UINT8(OBC_HEARTBEAT, 0),
    /* UTC time zone offset, default is UTC+8 */
    PARAM_INT8(TIMEZONE_OFT, 8),
};
PARAM_GROUP_DEFINE(SYSTEM, __param_list);