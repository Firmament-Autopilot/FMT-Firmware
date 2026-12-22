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
#include <firmament.h>
#include <string.h>

#include "module/config/osd_config.h"
#include "module/osd_msp/osd_msp.h"

#define TOML_DBG_E(...) toml_debug("OSD", "E", __VA_ARGS__)
#define TOML_DBG_W(...) toml_debug("OSD", "W", __VA_ARGS__)

#define MATCH(a, b) (strcmp(a, b) == 0)

static osd_config_t s_config = {
    .enable = true,
    .device = "serial4",
    .baudrate = 115200,
    .refresh_hz = 10,
    .rows = 20,
    .cols = 53,
    .heartbeat_ms = 500,
    .hud = true,
    .clear_interval_s = 0,
    .legacy = false,
    .dma_tx = false,
    .clear_each_frame = true,
    .test_pattern = false,
    .debug = false,
};

static void config_set_device(const char* name)
{
    size_t len;

    if (name == RT_NULL) {
        return;
    }

    len = strlen(name);
    if (len > OSD_CONFIG_DEVICE_MAX) {
        len = OSD_CONFIG_DEVICE_MAX;
    }

    memcpy(s_config.device, name, len);
    s_config.device[len] = '\0';
}

/*
 * Element names used by the optional [osd.elements] table. The order must
 * match osd_item_id_e in module/osd_msp/osd_items.h.
 */
static const char* const k_element_names[OSD_ITEM_COUNT] = {
    "arm", "mode", "battery", "alt", "speed", "vspeed",
    "gps", "home", "throttle", "warning", "timer",
};

static int element_id(const char* name)
{
    int i;

    for (i = 0; i < OSD_ITEM_COUNT; i++) {
        if (MATCH(name, k_element_names[i])) {
            return i;
        }
    }

    return -1;
}

static uint8_t clamp_position(int64_t value)
{
    if (value < 0) {
        return 0;
    }

    if (value > 255) {
        return 255;
    }

    return (uint8_t)value;
}

/*
 * [osd.elements]
 *     arm   = { enable = true,  row = 0, col = 0 }
 *     timer = { enable = false }
 * Missing keys keep the built-in layout: enable defaults to true and row/col
 * default to OSD_ITEM_POS_DEFAULT (use k_layout[]).
 */
static void config_parse_elements(toml_table_t* parent)
{
    toml_table_t* elements = toml_table_in(parent, "elements");
    const char* key;
    int i;

    if (elements == RT_NULL) {
        return;
    }

    for (i = 0; 0 != (key = toml_key_in(elements, i)); i++) {
        toml_table_t* elem = toml_table_in(elements, key);
        osd_item_cfg_t* cfg;
        int id = element_id(key);
        int bval;
        int64_t ival;

        if (id < 0) {
            TOML_DBG_W("unknown osd element: %s\n", key);
            continue;
        }

        if (elem == RT_NULL) {
            TOML_DBG_W("osd element %s is not a table\n", key);
            continue;
        }

        cfg = &s_config.items[id];
        cfg->configured = true;
        cfg->enable = true;
        cfg->row = OSD_ITEM_POS_DEFAULT;
        cfg->col = OSD_ITEM_POS_DEFAULT;

        if (toml_bool_in(elem, "enable", &bval) == 0) {
            cfg->enable = (bval != 0);
        } else {
            TOML_DBG_W("fail to parse %s.enable\n", key);
        }

        if (toml_int_in(elem, "row", &ival) == 0) {
            cfg->row = clamp_position(ival);
        } else {
            TOML_DBG_W("fail to parse %s.row\n", key);
        }

        if (toml_int_in(elem, "col", &ival) == 0) {
            cfg->col = clamp_position(ival);
        } else {
            TOML_DBG_W("fail to parse %s.col\n", key);
        }
    }
}

static void config_clamp(void){
    if (s_config.refresh_hz == 0) {
        s_config.refresh_hz = 10;
    } else if (s_config.refresh_hz > 30) {
        s_config.refresh_hz = 30;
    }

    if (s_config.rows == 0 || s_config.rows > OSD_DP_ROWS_MAX) {
        s_config.rows = OSD_DP_ROWS_MAX;
    }

    if (s_config.cols == 0 || s_config.cols > OSD_DP_COLS_MAX) {
        s_config.cols = OSD_DP_COLS_MAX;
    }

    if (s_config.baudrate == 0) {
        s_config.baudrate = 115200;
    } else if (s_config.baudrate != 115200) {
        /* DJI canvas mode is documented at 115200, other values may not lock. */
        TOML_DBG_W("baudrate %u is not the documented 115200\n",
                   (unsigned)s_config.baudrate);
    }
}

fmt_err_t osd_toml_config(toml_table_t* table)
{
    int i;
    const char* key;

    if (table == RT_NULL) {
        return FMT_EINVAL;
    }

    for (i = 0; 0 != (key = toml_key_in(table, i)); i++) {
        if (MATCH(key, "enable")) {
            int bval;

            if (toml_bool_in(table, key, &bval) == 0) {
                s_config.enable = (bval != 0);
            } else {
                TOML_DBG_W("fail to parse enable value\n");
            }
        } else if (MATCH(key, "device")) {
            char* name;

            if (toml_string_in(table, key, &name) == 0) {
                config_set_device(name);
            } else {
                TOML_DBG_W("fail to parse device value\n");
            }
        } else if (MATCH(key, "baudrate")) {
            int64_t ival;

            if (toml_int_in(table, key, &ival) == 0) {
                s_config.baudrate = (uint32_t)ival;
            } else {
                TOML_DBG_W("fail to parse baudrate value\n");
            }
        } else if (MATCH(key, "refresh-hz")) {
            int64_t ival;

            if (toml_int_in(table, key, &ival) == 0) {
                s_config.refresh_hz = (uint8_t)ival;
            } else {
                TOML_DBG_W("fail to parse refresh-hz value\n");
            }
        } else if (MATCH(key, "rows")) {
            int64_t ival;

            if (toml_int_in(table, key, &ival) == 0) {
                s_config.rows = (uint8_t)ival;
            } else {
                TOML_DBG_W("fail to parse rows value\n");
            }
        } else if (MATCH(key, "cols")) {
            int64_t ival;

            if (toml_int_in(table, key, &ival) == 0) {
                s_config.cols = (uint8_t)ival;
            } else {
                TOML_DBG_W("fail to parse cols value\n");
            }
        } else if (MATCH(key, "heartbeat-ms")) {
            int64_t ival;

            if (toml_int_in(table, key, &ival) == 0) {
                s_config.heartbeat_ms = (uint32_t)ival;
            } else {
                TOML_DBG_W("fail to parse heartbeat-ms value\n");
            }
        } else if (MATCH(key, "hud")) {
            int bval;

            if (toml_bool_in(table, key, &bval) == 0) {
                s_config.hud = (bval != 0);
            } else {
                TOML_DBG_W("fail to parse hud value\n");
            }
        } else if (MATCH(key, "clear-interval-s")) {
            int64_t ival;

            if (toml_int_in(table, key, &ival) == 0) {
                s_config.clear_interval_s = (uint8_t)ival;
            } else {
                TOML_DBG_W("fail to parse clear-interval-s value\n");
            }
        } else if (MATCH(key, "legacy")) {
            int bval;

            if (toml_bool_in(table, key, &bval) == 0) {
                s_config.legacy = (bval != 0);
            } else {
                TOML_DBG_W("fail to parse legacy value\n");
            }
        } else if (MATCH(key, "clear-each-frame")) {
            int bval;

            if (toml_bool_in(table, key, &bval) == 0) {
                s_config.clear_each_frame = (bval != 0);
            } else {
                TOML_DBG_W("fail to parse clear-each-frame value\n");
            }
        } else if (MATCH(key, "frame-gap-us")) {
            int64_t ival;

            if (toml_int_in(table, key, &ival) == 0) {
                s_config.frame_gap_us = (uint32_t)ival;
            } else {
                TOML_DBG_W("fail to parse frame-gap-us value\n");
            }
        } else if (MATCH(key, "test-pattern")) {
            int bval;

            if (toml_bool_in(table, key, &bval) == 0) {
                s_config.test_pattern = (bval != 0);
            } else {
                TOML_DBG_W("fail to parse test-pattern value\n");
            }
        } else if (MATCH(key, "dma-tx")) {
            int bval;

            if (toml_bool_in(table, key, &bval) == 0) {
                s_config.dma_tx = (bval != 0);
            } else {
                TOML_DBG_W("fail to parse dma-tx value\n");
            }
        } else if (MATCH(key, "debug")) {
            int bval;

            if (toml_bool_in(table, key, &bval) == 0) {
                s_config.debug = (bval != 0);
            } else {
                TOML_DBG_W("fail to parse debug value\n");
            }
        } else if (MATCH(key, "elements")) {
            /* Parsed by config_parse_elements() below. */
        } else {
            TOML_DBG_W("unknown config key: %s\n", key);
        }
    }

    config_parse_elements(table);

    config_clamp();

    if (!s_config.enable) {
        printf("[OSD] disabled by config\n");
        return FMT_EOK;
    }

    /*
     * A runtime failure (device missing, baudrate rejected) must NOT be
     * returned here: bsp_post_initialize() reloads the compiled-in default
     * configuration whenever bsp_parse_toml_sysconfig() fails, which would
     * re-initialize the whole system just because the OSD UART is absent.
     * Parse errors still propagate, a broken [osd] table is a config bug.
     */
    if (osd_msp_init(&s_config) != FMT_EOK) {
        TOML_DBG_E("osd_msp_init failed, OSD stays disabled\n");
    }

    return FMT_EOK;
}

const osd_config_t* osd_config_get(void)
{
    return &s_config;
}
