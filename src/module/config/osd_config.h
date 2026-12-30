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
#ifndef OSD_CONFIG_H__
#define OSD_CONFIG_H__

#include <firmament.h>

#include "module/osd_msp/osd_items.h"
#include "module/toml/toml.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OSD_CONFIG_DEVICE_MAX 15

typedef struct {
    bool enable;
    char device[OSD_CONFIG_DEVICE_MAX + 1];
    uint32_t baudrate;
    uint8_t refresh_hz;
    uint8_t rows;
    uint8_t cols;
    uint32_t heartbeat_ms;
    bool hud;
    uint8_t clear_interval_s;
    bool legacy;
    bool dma_tx;
    uint32_t frame_gap_us;
    bool clear_each_frame;
    bool test_pattern;
    bool debug;

    /* Optional per element overrides, see [osd.elements] below. */
    osd_item_cfg_t items[OSD_ITEM_COUNT];
} osd_config_t;

/**
 * @brief Parse the [osd] table of sysconfig.toml and start the OSD output.
 *
 * Example:
 *
 *   [osd]
 *       enable = true
 *       device = "serial4"
 *       baudrate = 115200
 *       refresh-hz = 10
 *       rows = 20
 *       cols = 53
 *       heartbeat-ms = 500
 *       debug = false
 *
 *       # Optional: enable/disable elements and move them on the canvas.
 *       # Known names: arm, mode, battery, alt, speed, vspeed, gps, home,
 *       #              throttle, warning, timer
 *       # Missing row/col keep the built-in layout; enable defaults to true.
 *       # Elements that do not fit the canvas are disabled automatically.
 *       [osd.elements]
 *           arm   = { enable = true,  row = 0, col = 0 }
 *           timer = { enable = false }
 *           alt   = { row = 1, col = 0 }
 */
fmt_err_t osd_toml_config(toml_table_t* table);

/* Parsed configuration, defaults when the table was absent. */
const osd_config_t* osd_config_get(void);

#ifdef __cplusplus
}
#endif

#endif /* OSD_CONFIG_H__ */
