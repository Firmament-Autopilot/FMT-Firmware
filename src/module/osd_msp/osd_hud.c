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
#include <string.h>

#include "module/osd_msp/osd_hud.h"

/*
 * ASCII only. DJI does not map the Betaflight AH bar glyphs (0x80..0x88) to
 * bars, they come out as digits and punctuation.
 *
 * The whole frame is cleared before it is drawn (Betaflight does the same), so
 * the horizon can be a simple dashed line, no erase bookkeeping is needed.
 */
#define AH_LINE_CHAR    '-'
#define AH_CENTER_CHAR  '+'

#define AH_UNITS_PER_ROW         9
#define AH_CENTER_UNITS          (OSD_HUD_CENTER_ROW * AH_UNITS_PER_ROW + 4)

/* Compass tape: 32 entries, 11.25 degrees each, index 0 is north. */
#define COMPASS_STEPS            32
#define COMPASS_STEP_DEG         (360.0f / COMPASS_STEPS)

static bool s_erase_old;
static int16_t s_prev_row[OSD_HUD_COLS];
static bool s_prev_valid[OSD_HUD_COLS];

void osd_hud_set_erase(bool enable)
{
    s_erase_old = enable;

    if (!enable) {
        memset(s_prev_valid, 0, sizeof(s_prev_valid));
    }
}

static char compass_glyph(int index)
{
    index = ((index % COMPASS_STEPS) + COMPASS_STEPS) % COMPASS_STEPS;

    switch (index) {
    case 0:
        return 'N';
    case 8:
        return 'E';
    case 16:
        return 'S';
    case 24:
        return 'W';
    default:
        break;
    }

    return (index % 4) == 0 ? '+' : '-';
}

void osd_hud_reset(void)
{
}

static void hud_put_char(osd_dp_t* dp, int row, int col, char ch)
{
    /*
     * osd_dp_write_string() measures the text with strnlen(), so the buffer
     * MUST be NUL terminated. Passing the address of a bare local char let it
     * walk into adjacent stack memory and send random trailing characters
     * (seen on screen as "MAX (" / "°f" right after every horizon dash).
     */
    char buf[2];

    buf[0] = ch;
    buf[1] = '\0';

    osd_dp_write_string(dp, (uint8_t)row, (uint8_t)col, 0, buf);
}

static bool hud_draw_horizon(osd_dp_t* dp, float roll_deg, float pitch_deg)
{
    const float slope = tanf(roll_deg * 0.017453293f);
    const int first_col = OSD_HUD_CENTER_COL - (OSD_HUD_COLS / 2);
    int i;

    for (i = 0; i < OSD_HUD_COLS; i++) {
        int dx = i - (OSD_HUD_COLS / 2);
        int units = AH_CENTER_UNITS
                    - (int)lroundf(slope * (float)dx * (float)AH_UNITS_PER_ROW)
                    + (int)lroundf(pitch_deg * (float)AH_UNITS_PER_ROW / OSD_HUD_PITCH_DEG_PER_ROW);
        int row = units / AH_UNITS_PER_ROW;

        if (row < 0) {
            row = 0;
        } else if (row >= (int)dp->rows) {
            row = (int)dp->rows - 1;
        }

        if (s_erase_old && s_prev_valid[i] && s_prev_row[i] != row) {
            hud_put_char(dp, s_prev_row[i], first_col + i, ' ');
        }

        hud_put_char(dp, row, first_col + i, AH_LINE_CHAR);
        s_prev_row[i] = (int16_t)row;
        s_prev_valid[i] = true;
    }

    /* Fixed aircraft reference at the visual centre. */
    if (OSD_HUD_CENTER_ROW < dp->rows) {
        hud_put_char(dp, OSD_HUD_CENTER_ROW, OSD_HUD_CENTER_COL - 1, AH_LINE_CHAR);
        hud_put_char(dp, OSD_HUD_CENTER_ROW, OSD_HUD_CENTER_COL, AH_CENTER_CHAR);
        hud_put_char(dp, OSD_HUD_CENTER_ROW, OSD_HUD_CENTER_COL + 1, AH_LINE_CHAR);
    }

    return true;
}

static bool hud_draw_compass(osd_dp_t* dp, float yaw_deg)
{
    char tape[OSD_HUD_COMPASS_LEN + 1];
    int heading_index = (int)lroundf(yaw_deg / COMPASS_STEP_DEG);
    int start;
    int i;

    heading_index = ((heading_index % COMPASS_STEPS) + COMPASS_STEPS) % COMPASS_STEPS;
    start = heading_index - (OSD_HUD_COMPASS_LEN / 2);

    for (i = 0; i < OSD_HUD_COMPASS_LEN; i++) {
        tape[i] = compass_glyph(start + i);
    }
    tape[OSD_HUD_COMPASS_LEN] = '\0';

    return osd_dp_write_string(dp, OSD_HUD_COMPASS_ROW, OSD_HUD_COMPASS_COL, 0, tape)
           == FMT_EOK;
}

bool osd_hud_update(osd_dp_t* dp, float roll_deg, float pitch_deg, float yaw_deg,
                    bool force)
{
    bool wrote = false;

    (void)force;

    if (dp == RT_NULL) {
        return false;
    }

    wrote |= hud_draw_horizon(dp, roll_deg, pitch_deg);
    wrote |= hud_draw_compass(dp, yaw_deg);

    return wrote;
}
