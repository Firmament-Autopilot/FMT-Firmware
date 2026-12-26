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
 * Select the primary or the backup of a sensor:
 * - the primary is used as long as it is not worse than the backup;
 * - when the backup is better (the primary is lost, or a GPS has no fix) it
 *   takes over at once;
 * - when the primary is as good as the backup again for RETURN_MS without a
 *   gap it is used again, at once if the backup gets worse than the primary;
 * - when both are lost nothing changes;
 * - after boot the primary gets BOOT_WAIT_MS to show up, a DroneCAN sensor
 *   starts later than an on-board one.
 */
#include "module/sensor/sensor_select.h"

#define RETURN_MS    10000
#define BOOT_WAIT_MS 10000

/* a sample of the source was received */
void sensor_select_report(struct sensor_select* sel, uint8_t src, uint8_t level, uint32_t now_ms)
{
    if (level >= SENSOR_LEVEL_ALIVE) {
        sel->src[src].alive = true;
        sel->src[src].alive_ms = now_ms;
    }
    if (level >= SENSOR_LEVEL_GOOD) {
        sel->src[src].good = true;
        sel->src[src].good_ms = now_ms;
    }
}

uint8_t sensor_select_level(const struct sensor_select* sel, uint8_t src, uint32_t now_ms)
{
    if (sel->src[src].good && now_ms - sel->src[src].good_ms <= sel->timeout_ms) {
        return SENSOR_LEVEL_GOOD;
    }
    if (sel->src[src].alive && now_ms - sel->src[src].alive_ms <= sel->timeout_ms) {
        return SENSOR_LEVEL_ALIVE;
    }
    return SENSOR_LEVEL_DEAD;
}

/* call it periodically, returns true when sel->used has changed */
bool sensor_select_update(struct sensor_select* sel, bool backup_usable, uint32_t now_ms)
{
    uint8_t primary = sensor_select_level(sel, SENSOR_PRIMARY, now_ms);
    uint8_t backup = backup_usable ? sensor_select_level(sel, SENSOR_BACKUP, now_ms) : SENSOR_LEVEL_DEAD;
    uint32_t last_ms;

    if (!sel->started) {
        sel->started = true;
        sel->start_ms = now_ms;
    }

    if (sel->used == SENSOR_PRIMARY) {
        if (backup <= primary) {
            return false;
        }
        if (!sel->src[SENSOR_PRIMARY].alive && now_ms - sel->start_ms < BOOT_WAIT_MS) {
            return false;
        }
        sel->used = SENSOR_BACKUP;
        sel->recovering = false;
        return true;
    }

    if (primary == SENSOR_LEVEL_DEAD || primary < backup) {
        sel->recovering = false;
        return false;
    }
    if (primary == backup) {
        if (!sel->recovering) {
            sel->recovering = true;
            sel->recover_ms = now_ms;
        }
        /* up to the last sample, the primary can be silent since then */
        last_ms = primary == SENSOR_LEVEL_GOOD ? sel->src[SENSOR_PRIMARY].good_ms : sel->src[SENSOR_PRIMARY].alive_ms;
        if ((int32_t)(last_ms - sel->recover_ms) < RETURN_MS) {
            return false;
        }
    }
    sel->used = SENSOR_PRIMARY;
    sel->recovering = false;
    return true;
}
