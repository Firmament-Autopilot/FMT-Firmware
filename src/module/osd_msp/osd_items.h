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
#ifndef OSD_MSP_OSD_ITEMS_H__
#define OSD_MSP_OSD_ITEMS_H__

#include <firmament.h>

#include "module/osd_msp/displayport.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Maximum element text length, matching MSP DisplayPort's per-string limit. */
#define OSD_ITEM_TEXT_MAX 30

typedef enum {
    OSD_ITEM_ARM = 0,
    OSD_ITEM_MODE,
    OSD_ITEM_STATE,
    OSD_ITEM_BATTERY,
    OSD_ITEM_ALT,
    OSD_ITEM_SPEED,
    OSD_ITEM_VSPEED,
    OSD_ITEM_GPS,
    OSD_ITEM_HOME,
    OSD_ITEM_THROTTLE,
    OSD_ITEM_WARNING,
    OSD_ITEM_TIMER,
    OSD_ITEM_COUNT
} osd_item_id_e;

typedef struct {
    uint8_t row;
    uint8_t col;
    uint8_t width;
    uint8_t attr; /* wire attribute byte, see OSD_DP_ATTR_* */

    /* Always exactly 'width' characters, padded with spaces, NUL terminated. */
    char text[OSD_ITEM_TEXT_MAX + 1];
    bool dirty;
    bool enabled;
} osd_item_t;

/* "keep the layout table value" marker for osd_item_cfg_t.row / col. */
#define OSD_ITEM_POS_DEFAULT 0xFFu

/* Per element override, filled from the optional [osd.elements] table. */
typedef struct {
    bool configured; /* an [osd.elements.<name>] table was present */
    bool enable;
    uint8_t row; /* OSD_ITEM_POS_DEFAULT = keep k_layout[] value */
    uint8_t col;
} osd_item_cfg_t;

/* Fill the static canvas layout, all elements are marked dirty. */
void osd_items_init(void);

/*
 * Apply per element overrides parsed from [osd.elements].
 * Elements whose row is outside rows, or whose text does not fit inside cols,
 * are disabled instead of drawn off canvas.
 */
void osd_items_apply_config(const osd_item_cfg_t* cfg, uint8_t count,
                            uint8_t rows, uint8_t cols);

/* Snapshot uMCN topics, format every element and mark changed ones dirty. */
void osd_items_update(void);

/* Force the next update to mark every element dirty (full refresh). */
void osd_items_invalidate(void);

/* Clear the dirty flags, call it once the elements have been sent. */
void osd_items_commit(void);

/* Element accessors, NULL when index is out of range. */
const osd_item_t* osd_items_get(uint8_t index);
uint8_t osd_items_count(void);

/*
 * Attitude snapshot for the optional HUD overlay, in degrees.
 * Returns false when INS data is missing or attitude is not valid yet.
 */
bool osd_items_get_attitude(float* roll_deg, float* pitch_deg, float* yaw_deg);

/* Armed state, used by the MSP_STATUS reply. */
bool osd_items_get_armed(void);

#ifdef __cplusplus
}
#endif

#endif /* OSD_MSP_OSD_ITEMS_H__ */
