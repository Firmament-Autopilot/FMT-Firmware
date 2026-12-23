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
#include <firmament.h>
#include <string.h>

#include "module/config/dronecan_config.h"
#include "module/toml/toml.h"

#define TOML_DBG_E(...)          toml_debug("DroneCAN", "E", __VA_ARGS__)
#define TOML_DBG_W(...)          toml_debug("DroneCAN", "W", __VA_ARGS__)

#define MATCH(a, b)              (strcmp(a, b) == 0)

#define DRONECAN_DEFAULT_NODE_ID 10

static dronecan_config config = {
    .enable = false,
    .device = { NULL },
    .device_num = 0,
    .node_id = DRONECAN_DEFAULT_NODE_ID,
    .dna_server = true,
    .time_sync = true,
    .mag = DRONECAN_SENSOR_OFF,
    .baro = DRONECAN_SENSOR_OFF,
    .gps = DRONECAN_SENSOR_OFF,
    .rgb = true,
};

static fmt_err_t parse_bool(toml_table_t* table, const char* key, bool* val)
{
    int bval;

    if (toml_bool_in(table, key, &bval) != 0) {
        TOML_DBG_E("fail to parse %s\n", key);
        return FMT_EINVAL;
    }
    *val = bval ? true : false;

    return FMT_EOK;
}

/* the sensors of [dronecan]: false, true / "primary" or "backup" */
static fmt_err_t parse_source(toml_table_t* table, const char* key, uint8_t* val)
{
    int bval;
    char* str;
    fmt_err_t err = FMT_EOK;

    if (toml_bool_in(table, key, &bval) == 0) {
        *val = bval ? DRONECAN_SENSOR_PRIMARY : DRONECAN_SENSOR_OFF;
        return FMT_EOK;
    }
    if (toml_string_in(table, key, &str) != 0) {
        TOML_DBG_E("fail to parse %s\n", key);
        return FMT_EINVAL;
    }
    if (MATCH(str, "primary")) {
        *val = DRONECAN_SENSOR_PRIMARY;
    } else if (MATCH(str, "backup")) {
        *val = DRONECAN_SENSOR_BACKUP;
    } else {
        TOML_DBG_E("%s must be false, true, \"primary\" or \"backup\"\n", key);
        err = FMT_EINVAL;
    }
    rt_free(str);

    return err;
}

/* device = "can1" or device = ["can1", "can2"] */
static fmt_err_t parse_device(toml_table_t* table, const char* key)
{
    toml_array_t* array;

    if (toml_string_in(table, key, &config.device[0]) == 0) {
        config.device_num = 1;
        return FMT_EOK;
    }

    array = toml_array_in(table, key);
    if (array == NULL || toml_array_nelem(array) < 1 || toml_array_nelem(array) > DRONECAN_CONFIG_MAX_DEVICE) {
        TOML_DBG_E("device must be a name or an array of up to %d names\n", DRONECAN_CONFIG_MAX_DEVICE);
        return FMT_EINVAL;
    }
    for (int i = 0; i < toml_array_nelem(array); i++) {
        toml_raw_t raw = toml_raw_at(array, i);
        if (raw == 0 || toml_rtos(raw, &config.device[i]) != 0) {
            TOML_DBG_E("fail to parse device\n");
            return FMT_EINVAL;
        }
    }
    config.device_num = toml_array_nelem(array);

    return FMT_EOK;
}

/**
 * Parse the dronecan table
 *
 * @param table toml table
 *
 * @return FMT Errors
 */
fmt_err_t dronecan_toml_config(toml_table_t* table)
{
    int i;
    const char* key;
    int64_t ival;

    for (i = 0; 0 != (key = toml_key_in(table, i)); i++) {
        if (MATCH(key, "device")) {
            FMT_TRY(parse_device(table, key));
        } else if (MATCH(key, "node-id")) {
            if (toml_int_in(table, key, &ival) != 0 || ival < 1 || ival > 127) {
                TOML_DBG_E("illegal node-id\n");
                return FMT_EINVAL;
            }
            config.node_id = (uint8_t)ival;
        } else if (MATCH(key, "dna-server")) {
            FMT_TRY(parse_bool(table, key, &config.dna_server));
        } else if (MATCH(key, "time-sync")) {
            FMT_TRY(parse_bool(table, key, &config.time_sync));
        } else if (MATCH(key, "mag")) {
            FMT_TRY(parse_source(table, key, &config.mag));
        } else if (MATCH(key, "baro")) {
            FMT_TRY(parse_source(table, key, &config.baro));
        } else if (MATCH(key, "gps")) {
            FMT_TRY(parse_source(table, key, &config.gps));
        } else if (MATCH(key, "rgb")) {
            FMT_TRY(parse_bool(table, key, &config.rgb));
        } else {
            TOML_DBG_W("unknown config key: %s\n", key);
        }
    }

    if (config.device_num == 0) {
        TOML_DBG_E("device is not set\n");
        return FMT_EINVAL;
    }
    config.enable = true;

    return FMT_EOK;
}

/**
 * DroneCAN configuration, enable is false without a [dronecan] table
 */
const dronecan_config* dronecan_get_config(void)
{
    return &config;
}
