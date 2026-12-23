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
#ifndef SENSOR_SELECT_H__
#define SENSOR_SELECT_H__

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SENSOR_PRIMARY     0
#define SENSOR_BACKUP      1
#define SENSOR_SOURCE_NUM  2

/* quality of a source, higher is better */
#define SENSOR_LEVEL_DEAD  0 /* no data */
#define SENSOR_LEVEL_ALIVE 1 /* sends data that can not be used, e.g. a GPS without fix */
#define SENSOR_LEVEL_GOOD  2

struct sensor_select {
    uint32_t timeout_ms; /* set by the user: a source without a sample for this time is lost */

    uint8_t used; /* SENSOR_PRIMARY or SENSOR_BACKUP */
    bool started;
    bool recovering;
    uint32_t start_ms;
    uint32_t recover_ms;
    struct {
        bool alive;
        bool good;
        uint32_t alive_ms;
        uint32_t good_ms;
    } src[SENSOR_SOURCE_NUM];
};

void sensor_select_report(struct sensor_select* sel, uint8_t src, uint8_t level, uint32_t now_ms);
uint8_t sensor_select_level(const struct sensor_select* sel, uint8_t src, uint32_t now_ms);
bool sensor_select_update(struct sensor_select* sel, bool backup_usable, uint32_t now_ms);

#ifdef __cplusplus
}
#endif

#endif
