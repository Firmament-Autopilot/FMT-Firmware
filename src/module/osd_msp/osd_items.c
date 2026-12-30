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
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "model/control/control_interface.h"
#include "model/fms/fms_interface.h"
#include "model/ins/ins_interface.h"
#include "module/osd_msp/osd_items.h"
#include "module/pmu/power_manager.h"
#include "module/sensor/sensor_hub.h"

MCN_DECLARE(ins_output);
MCN_DECLARE(fms_output);
MCN_DECLARE(control_output);
MCN_DECLARE(bat_status);
MCN_DECLARE(sensor_gps);

/* INS_Out_Bus.flag bits, see INS_Flag in model/ins/ins_interface.h */
#define INS_FLAG_ATT_VALID     (1u << 2)
#define INS_FLAG_VEL_VALID     (1u << 4)
#define INS_FLAG_WGS84_VALID   (1u << 5)
#define INS_FLAG_XY_R_VALID    (1u << 6)
#define INS_FLAG_H_R_VALID     (1u << 7)

/* FMS_Out_Bus.status, see enum VehicleStatus */
#define VEHICLE_STATUS_ARM     3
#define VEHICLE_STATUS_STBY    2

/* FMS_Out_Bus.error is a mask, see enum FMS_Error */
#define FMS_ERROR_MODE_DEGRADE (1u << 0)
#define FMS_ERROR_LOST_LINK    (1u << 1)
#define FMS_ERROR_LOW_BATTERY  (1u << 2)

typedef struct {
    uint8_t row;
    uint8_t col;
    uint8_t width;
} osd_item_layout_t;

/*
 * 53 x 20 canvas, top left is (0, 0). Keep these in sync with
 * the MSP DisplayPort 53x20 canvas layout.
 */
static const osd_item_layout_t k_layout[OSD_ITEM_COUNT] = {
    [OSD_ITEM_ARM] = { 0, 0, 6 },
    [OSD_ITEM_MODE] = { 0, 8, 13 },
    [OSD_ITEM_STATE] = { 0, 21, 13 },
    [OSD_ITEM_BATTERY] = { 0, 40, 13 },
    [OSD_ITEM_ALT] = { 1, 0, 11 },
    [OSD_ITEM_SPEED] = { 2, 0, 12 },
    [OSD_ITEM_VSPEED] = { 3, 0, 9 },
    [OSD_ITEM_GPS] = { 4, 0, 10 },
    [OSD_ITEM_HOME] = { 5, 0, 14 },
    [OSD_ITEM_THROTTLE] = { 18, 0, 24 },
    [OSD_ITEM_WARNING] = { 19, 16, 20 },
    [OSD_ITEM_TIMER] = { 19, 40, 10 },
};

static osd_item_t s_items[OSD_ITEM_COUNT];

static INS_Out_Bus s_ins;
static FMS_Out_Bus s_fms;
static Control_Out_Bus s_ctrl;
static struct battery_status s_bat;
static gps_data_t s_gps;

static bool s_ins_valid;
static bool s_fms_valid;
static bool s_ctrl_valid;
static bool s_bat_valid;
static bool s_gps_valid;

static int32_t scale_round(float value, int32_t scale)
{
    return (int32_t)(value * (float)scale + (value >= 0.0f ? 0.5f : -0.5f));
}

static void item_fmt_arm(char* buf, size_t n, uint8_t* attr)
{
    uint8_t status = s_fms_valid ? s_fms.status : 0;

    *attr = 0;

    if (status == VEHICLE_STATUS_ARM) {
        snprintf(buf, n, "ARM");
    } else if (status == VEHICLE_STATUS_STBY) {
        snprintf(buf, n, "STBY");
    } else {
        snprintf(buf, n, "DISARM");
        *attr = OSD_DP_ATTR_BLINK;
    }
}

static const char* state_name(uint8_t state)
{
    /* enum VehicleState, see model/fms/<model>/lib/FMS_types.h */
    switch (state) {
    case 3:
        return "OFFB";
    case 4:
        return "MISSION";
    case 6:
        return "HOLD";
    case 7:
        return "ACRO";
    case 8:
        return "STAB";
    case 9:
        return "ALT";
    case 10:
        return "POS";
    case 12:
        return "MANUAL";
    case 15:
        return "LAND";
    case 16:
        return "RTH";
    case 17:
        return "TAKEOFF";
    default:
        return "---";
    }
}

static const char* mode_name(uint8_t mode)
{
    /* enum VehicleState, see model/fms/<model>/lib/FMS_types.h */
    switch (mode) {
    case 0:
        return "NONE";
    case 1:
        return "MANUAL";
    case 2:
        return "ACRO";
    case 3:
        return "STAB";
    case 4:
        return "ALT";
    case 5:
        return "POS";
    case 6:
        return "MISSION";
    case 7:
        return "OFFB";
    default:
        return "---";
    }
}

static void item_fmt_mode(char* buf, size_t n, uint8_t* attr)
{
    *attr = 0;
    snprintf(buf, n, "MOD: %s", mode_name(s_fms_valid ? s_fms.mode : 0));
}

static void item_fmt_state(char* buf, size_t n, uint8_t* attr)
{
    *attr = 0;
    snprintf(buf, n, "STA: %s", state_name(s_fms_valid ? s_fms.state : 0));
}

static void item_fmt_battery(char* buf, size_t n, uint8_t* attr)
{
    int v10;
    int cur;
    char pct_buf[8];
    const char* pct_txt;

    *attr = 0;

    if (!s_bat_valid || !s_bat.connected) {
        snprintf(buf, n, "BAT ---");
        return;
    }

    /*
     * bat_status publishes battery_voltage in millivolts and
     * battery_current in milliamps (power_manage.c). Convert before
     * scaling: the old code treated millivolts as volts, so 12300 mV
     * was printed as "12300.0V".
     */
    v10 = scale_round(s_bat.battery_voltage / 1000.0f, 10); /* V -> deci-volts */
    cur = scale_round(s_bat.battery_current / 1000.0f, 1);  /* mA -> A */

    if (s_bat.battery_remaining < 0.0f) {
        pct_txt = "--";
    } else {
        int pct = scale_round(s_bat.battery_remaining, 1);

        if (pct > 100) {
            pct = 100;
        }

        snprintf(pct_buf, sizeof(pct_buf), "%d%%", pct);
        pct_txt = pct_buf;
    }

    if (cur > 0) {
        snprintf(buf, n, "%d.%dV %dA %s", (int)(v10 / 10), (int)(v10 % 10), cur, pct_txt);
    } else {
        snprintf(buf, n, "%d.%dV -- %s", (int)(v10 / 10), (int)(v10 % 10), pct_txt);
    }
}

static void item_fmt_alt(char* buf, size_t n, uint8_t* attr)
{
    int32_t d10;
    int32_t abs_v;

    *attr = 0;

    if (!s_ins_valid || (s_ins.flag & INS_FLAG_H_R_VALID) == 0) {
        snprintf(buf, n, "ALT ---");
        return;
    }

    d10 = scale_round(s_ins.h_R, 10);
    abs_v = (d10 < 0) ? -d10 : d10;

    snprintf(buf, n, "ALT %s%d.%dm", (d10 < 0) ? "-" : "", (int)(abs_v / 10), (int)(abs_v % 10));
}

static void item_fmt_speed(char* buf, size_t n, uint8_t* attr)
{
    float ground_speed;
    int32_t cm;

    *attr = 0;

    if (!s_ins_valid || (s_ins.flag & INS_FLAG_VEL_VALID) == 0) {
        snprintf(buf, n, "SPD ---");
        return;
    }

    ground_speed = sqrtf(s_ins.vn * s_ins.vn + s_ins.ve * s_ins.ve);
    cm = scale_round(ground_speed, 100);

    snprintf(buf, n, "SPD %d.%02dm/s", (int)(cm / 100), (int)(cm % 100));
}

static void item_fmt_vspeed(char* buf, size_t n, uint8_t* attr)
{
    int32_t d10;
    int32_t abs_v;

    *attr = 0;

    if (!s_ins_valid || (s_ins.flag & INS_FLAG_VEL_VALID) == 0) {
        snprintf(buf, n, "VSPD ---");
        return;
    }

    /* vd is positive downwards */
    d10 = scale_round(-s_ins.vd, 10);
    abs_v = (d10 < 0) ? -d10 : d10;

    snprintf(buf, n, "VSPD %c%d.%d", (d10 < 0) ? '-' : '+', (int)(abs_v / 10), (int)(abs_v % 10));
}

static void item_fmt_gps(char* buf, size_t n, uint8_t* attr)
{
    const char* fix;

    *attr = 0;

    if (!s_gps_valid) {
        snprintf(buf, n, "GPS ---");
        return;
    }

    switch (s_gps.fixType) {
    case 2:
        fix = "2D";
        break;
    case 3:
    case 4:
        fix = "3D";
        break;
    default:
        fix = "---";
        break;
    }

    snprintf(buf, n, "GPS %u %s", (unsigned)s_gps.numSV, fix);
}

static void item_fmt_home(char* buf, size_t n, uint8_t* attr)
{
    float dx;
    float dy;
    float dist;
    float bearing;

    *attr = 0;

    if (!s_ins_valid || !s_fms_valid || (s_ins.flag & INS_FLAG_XY_R_VALID) == 0) {
        snprintf(buf, n, "HOME ---");
        return;
    }

    /* Local frame is NED, x_R is north and y_R is east. */
    dx = s_ins.x_R - s_fms.home[0];
    dy = s_ins.y_R - s_fms.home[1];
    dist = sqrtf(dx * dx + dy * dy);
    bearing = atan2f(dy, dx) * (180.0f / 3.14159265f);

    if (bearing < 0.0f) {
        bearing += 360.0f;
    }

    snprintf(buf, n, "HOME %dm %03d°", (int)(dist + 0.5f), (int)(bearing + 0.5f) % 360);
}

static void item_fmt_throttle(char* buf, size_t n, uint8_t* attr)
{
    int percent[4];

    *attr = 0;

    if (!s_ctrl_valid) {
        snprintf(buf, n, "THR ---");
        return;
    }

    /* we only display first four rotors throttle */
    for (uint8_t i = 0; i < 4; i++) {
        if (s_ctrl.actuator_cmd[i] > 0) {
            percent[i] = (s_ctrl.actuator_cmd[i] - 1000) / 10.0;
        } else {
            percent[i] = 0;
        }
    }

    snprintf(buf, n, "THR %d%% %d%% %d%% %d%%", percent[0], percent[1], percent[2], percent[3]);
}

static void item_fmt_warning(char* buf, size_t n, uint8_t* attr)
{
    const char* warn = RT_NULL;

    *attr = 0;

    if (s_fms_valid && (s_fms.error & FMS_ERROR_LOW_BATTERY)) {
        warn = "LOW BATTERY";
    } else if (s_fms_valid && (s_fms.error & FMS_ERROR_LOST_LINK)) {
        warn = "LOST LINK";
    } else if (s_fms_valid && (s_fms.error & FMS_ERROR_MODE_DEGRADE)) {
        warn = "MODE DEGRADE";
    } else if (s_bat_valid && s_bat.connected && s_bat.battery_remaining >= 0.0f
               && s_bat.battery_remaining < 20.0f) {
        warn = "LOW BATTERY";
    }

    snprintf(buf, n, "%s", (warn != RT_NULL) ? warn : "");
}

static void item_fmt_timer(char* buf, size_t n, uint8_t* attr)
{
    uint32_t seconds = systime_now_ms() / 1000u;

    *attr = 0;
    snprintf(buf, n, "Fly %02u:%02u", (unsigned)((seconds / 60u) % 100u), (unsigned)(seconds % 60u));
}

static void osd_item_format(osd_item_id_e id, char* buf, size_t n, uint8_t* attr)
{
    switch (id) {
    case OSD_ITEM_ARM:
        item_fmt_arm(buf, n, attr);
        break;
    case OSD_ITEM_MODE:
        item_fmt_mode(buf, n, attr);
        break;
    case OSD_ITEM_STATE:
        item_fmt_state(buf, n, attr);
        break;
    case OSD_ITEM_BATTERY:
        item_fmt_battery(buf, n, attr);
        break;
    case OSD_ITEM_ALT:
        item_fmt_alt(buf, n, attr);
        break;
    case OSD_ITEM_SPEED:
        item_fmt_speed(buf, n, attr);
        break;
    case OSD_ITEM_VSPEED:
        item_fmt_vspeed(buf, n, attr);
        break;
    case OSD_ITEM_GPS:
        item_fmt_gps(buf, n, attr);
        break;
    case OSD_ITEM_HOME:
        item_fmt_home(buf, n, attr);
        break;
    case OSD_ITEM_THROTTLE:
        item_fmt_throttle(buf, n, attr);
        break;
    case OSD_ITEM_WARNING:
        item_fmt_warning(buf, n, attr);
        break;
    case OSD_ITEM_TIMER:
        item_fmt_timer(buf, n, attr);
        break;
    default:
        *attr = 0;
        buf[0] = '\0';
        break;
    }
}

static void osd_items_read_inputs(void)
{
    s_ins_valid = (mcn_copy_from_hub(MCN_HUB(ins_output), &s_ins) == FMT_EOK);
    s_fms_valid = (mcn_copy_from_hub(MCN_HUB(fms_output), &s_fms) == FMT_EOK);
    s_ctrl_valid = (mcn_copy_from_hub(MCN_HUB(control_output), &s_ctrl) == FMT_EOK);
    s_bat_valid = (mcn_copy_from_hub(MCN_HUB(bat_status), &s_bat) == FMT_EOK);
    s_gps_valid = (mcn_copy_from_hub(MCN_HUB(sensor_gps), &s_gps) == FMT_EOK);
}

static void osd_item_apply(osd_item_t* item, const char* text, uint8_t attr)
{
    char padded[OSD_ITEM_TEXT_MAX + 1];
    size_t len = 0;

    /* Pad to a fixed width so a shorter value cannot leave ghosts behind. */
    while (len < item->width && text[len] != '\0') {
        len++;
    }

    memcpy(padded, text, len);
    memset(&padded[len], ' ', (size_t)(item->width - len));
    padded[item->width] = '\0';

    item->attr = attr;

    if (strncmp(item->text, padded, item->width) != 0) {
        memcpy(item->text, padded, (size_t)item->width + 1u);
        item->dirty = true;
    }
}

void osd_items_init(void)
{
    uint8_t i;

    for (i = 0; i < OSD_ITEM_COUNT; i++) {
        s_items[i].row = k_layout[i].row;
        s_items[i].col = k_layout[i].col;
        s_items[i].width = k_layout[i].width;
        s_items[i].attr = 0;
        memset(s_items[i].text, ' ', s_items[i].width);
        s_items[i].text[s_items[i].width] = '\0';
        s_items[i].dirty = true;
        s_items[i].enabled = true;
    }
}

void osd_items_apply_config(const osd_item_cfg_t* cfg, uint8_t count,
                            uint8_t rows, uint8_t cols)
{
    uint8_t i;

    if (cfg == RT_NULL) {
        return;
    }

    if (count > OSD_ITEM_COUNT) {
        count = OSD_ITEM_COUNT;
    }

    for (i = 0; i < count; i++) {
        osd_item_t* item = &s_items[i];

        if (!cfg[i].configured) {
            continue;
        }

        item->enabled = cfg[i].enable;

        if (cfg[i].row != OSD_ITEM_POS_DEFAULT) {
            item->row = cfg[i].row;
        }

        if (cfg[i].col != OSD_ITEM_POS_DEFAULT) {
            item->col = cfg[i].col;
        }

        /* Keep every element fully inside the canvas, never draw off screen. */
        if (item->row >= rows) {
            item->enabled = false;
        }

        if ((uint16_t)item->col + item->width > cols) {
            if (cols > item->width) {
                item->col = (uint8_t)(cols - item->width);
            } else {
                item->enabled = false;
            }
        }

        item->dirty = true;
    }
}

void osd_items_update(void)
{
    uint8_t i;

    osd_items_read_inputs();

    for (i = 0; i < OSD_ITEM_COUNT; i++) {
        char raw[OSD_ITEM_TEXT_MAX + 1] = { 0 };
        uint8_t attr = 0;

        if (!s_items[i].enabled) {
            continue;
        }

        osd_item_format((osd_item_id_e)i, raw, sizeof(raw), &attr);
        osd_item_apply(&s_items[i], raw, attr);
    }
}

void osd_items_invalidate(void)
{
    uint8_t i;

    for (i = 0; i < OSD_ITEM_COUNT; i++) {
        s_items[i].dirty = true;
    }
}

void osd_items_commit(void)
{
    uint8_t i;

    for (i = 0; i < OSD_ITEM_COUNT; i++) {
        s_items[i].dirty = false;
    }
}

const osd_item_t* osd_items_get(uint8_t index)
{
    if (index >= OSD_ITEM_COUNT) {
        return RT_NULL;
    }

    return &s_items[index];
}

uint8_t osd_items_count(void)
{
    return (uint8_t)OSD_ITEM_COUNT;
}

bool osd_items_get_armed(void)
{
    /* TODO: export the real armed state through mcn once available. */
    return false;
}

bool osd_items_get_attitude(float* roll_deg, float* pitch_deg, float* yaw_deg)
{
    float yaw;

    if (!s_ins_valid || (s_ins.flag & INS_FLAG_ATT_VALID) == 0) {
        return false;
    }

    if (roll_deg != RT_NULL) {
        *roll_deg = s_ins.phi * 57.2957795f;
    }

    if (pitch_deg != RT_NULL) {
        *pitch_deg = s_ins.theta * 57.2957795f;
    }

    if (yaw_deg != RT_NULL) {
        yaw = s_ins.psi * 57.2957795f;

        while (yaw < 0.0f) {
            yaw += 360.0f;
        }
        while (yaw >= 360.0f) {
            yaw -= 360.0f;
        }

        *yaw_deg = yaw;
    }

    return true;
}
