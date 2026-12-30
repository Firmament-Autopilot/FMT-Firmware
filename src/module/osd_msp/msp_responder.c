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
#include <string.h>

#include "module/osd_msp/msp_encoder.h"
#include "module/osd_msp/msp_responder.h"

/*
 * Minimal MSP v1 responder for the displayport UART.
 *
 * Betaflight answers MSP requests on this port (msp.c). HD VTXs use it, for
 * example, to announce their canvas size with MSP_SET_OSD_CANVAS (188) and to
 * read the armed state with MSP_STATUS (101).
 */
enum {
    RS_IDLE = 0,
    RS_MAGIC_M,
    RS_DIR,
    RS_SIZE,
    RS_CMD,
    RS_PAYLOAD,
    RS_CRC,
};

static void resp_reply(msp_resp_t* r, uint8_t cmd, const uint8_t* data, uint8_t len)
{
    if (r == RT_NULL || r->dp == RT_NULL) {
        return;
    }

    osd_dp_send_raw(r->dp, cmd, data, len);
}

static void resp_handle(msp_resp_t* r)
{
    uint8_t buf[16];

    r->requests++;
    r->last_cmd = r->cmd;

    switch (r->cmd) {
    case MSP_CMD_API_VERSION:
        /* protocol version, API major, API minor */
        buf[0] = 0;
        buf[1] = 1;
        buf[2] = 46;
        resp_reply(r, r->cmd, buf, 3);
        break;

    case MSP_CMD_FC_VARIANT:
        buf[0] = 'F';
        buf[1] = 'M';
        buf[2] = 'T';
        buf[3] = ' ';
        resp_reply(r, r->cmd, buf, 4);
        break;

    case MSP_CMD_FC_VERSION:
        /* year - 2000, month, patch: HD VTXs get exactly 3 bytes */
        buf[0] = 26;
        buf[1] = 11;
        buf[2] = 0;
        resp_reply(r, r->cmd, buf, 3);
        break;

    case MSP_CMD_STATUS: {
        uint32_t flags = r->armed ? 1u : 0u;

        buf[0] = (uint8_t)(1000 & 0xff);
        buf[1] = (uint8_t)(1000 >> 8);
        buf[2] = 0;
        buf[3] = 0;
        buf[4] = 0x2f; /* acc/baro/mag/gps/gyro present */
        buf[5] = 0;
        buf[6] = (uint8_t)(flags & 0xff);
        buf[7] = (uint8_t)((flags >> 8) & 0xff);
        buf[8] = (uint8_t)((flags >> 16) & 0xff);
        buf[9] = (uint8_t)((flags >> 24) & 0xff);
        buf[10] = 0; /* pid profile */
        buf[11] = 0; /* average load */
        buf[12] = 0;
        resp_reply(r, r->cmd, buf, 13);
        break;
    }

    case MSP_CMD_SET_OSD_CANVAS:
        /* VTX reports its canvas; adopt it like Betaflight does. */
        if (r->size >= 2) {
            uint8_t cols = r->payload[0];
            uint8_t rows = r->payload[1];

            if (cols > 0 && cols <= OSD_DP_COLS_MAX && rows > 0 && rows <= OSD_DP_ROWS_MAX) {
                r->dp->cols = cols;
                r->dp->rows = rows;
            }
        }
        resp_reply(r, r->cmd, RT_NULL, 0);
        break;

    case MSP_CMD_OSD_CANVAS:
        buf[0] = r->dp->cols;
        buf[1] = r->dp->rows;
        resp_reply(r, r->cmd, buf, 2);
        break;

    case MSP_CMD_OSD_CONFIG: {
        /*
         * Reply in the API 1.46 "legacy" layout Betaflight uses for HD VTX
         * ports (msp.c, case MSP_OSD_CONFIG): flags, video system, alarms,
         * item count and positions, stats/timers/warnings, profiles.
         * OSD_STAT_COUNT = 31, OSD_TIMER_COUNT = 2, OSD_WARNING_COUNT = 20.
         */
        static const uint8_t header[] = {
            0x61,       /* FEATURE | MSP_DEVICE | DEVICE_DETECTED */
            3,          /* VIDEO_SYSTEM_HD */
            0,          /* units: metric */
            0,          /* rssi_alarm */
            0, 0,       /* cap_alarm */
            0,          /* old timer alarm */
            80,         /* OSD_ITEM_COUNT_API_1_46 */
            0, 0,       /* alt_alarm */
        };
        uint8_t payload[260];
        int pos = 0;
        int i;

        memcpy(&payload[pos], header, sizeof(header));
        pos += sizeof(header);

        for (i = 0; i < 80; i++) {
            payload[pos++] = 0; /* item position: hidden */
            payload[pos++] = 0;
        }

        payload[pos++] = 31; /* OSD_STAT_COUNT */
        for (i = 0; i < 31; i++) {
            payload[pos++] = 0;
        }

        payload[pos++] = 2; /* OSD_TIMER_COUNT */
        for (i = 0; i < 2; i++) {
            payload[pos++] = 0;
            payload[pos++] = 0;
        }

        payload[pos++] = 0; /* enabledWarnings low */
        payload[pos++] = 0;
        payload[pos++] = 20; /* OSD_WARNING_COUNT */
        payload[pos++] = 0;
        payload[pos++] = 0;
        payload[pos++] = 0;
        payload[pos++] = 0;

        payload[pos++] = 1; /* profiles */
        payload[pos++] = 1;
        payload[pos++] = 0; /* overlay radio mode */
        payload[pos++] = 0; /* camera frame width */
        payload[pos++] = 0; /* camera frame height */
        payload[pos++] = 0; /* link quality alarm */
        payload[pos++] = 0;

        resp_reply(r, r->cmd, payload, (uint8_t)pos);
        break;
    }

    default:
        /* Unknown request: keep quiet, just count it (see osd stat). */
        break;
    }
}

static void resp_byte(msp_resp_t* r, uint8_t b)
{
    switch (r->state) {
    case RS_IDLE:
        if (b == '$') {
            r->state = RS_MAGIC_M;
        }
        break;

    case RS_MAGIC_M:
        r->state = (b == 'M' || b == 'X') ? RS_DIR : RS_IDLE;
        break;

    case RS_DIR:
        /* Only v1 requests ($M<, $X<) are handled. */
        r->state = (b == '<') ? RS_SIZE : RS_IDLE;
        break;

    case RS_SIZE:
        r->size = b;
        r->crc = b;
        r->idx = 0;
        r->state = RS_CMD;
        break;

    case RS_CMD:
        r->cmd = b;
        r->crc ^= b;
        r->state = (r->size > 0) ? RS_PAYLOAD : RS_CRC;
        break;

    case RS_PAYLOAD:
        if (r->idx < sizeof(r->payload)) {
            r->payload[r->idx] = b;
        }
        r->idx++;
        r->crc ^= b;

        if (r->idx >= r->size) {
            r->state = RS_CRC;
        }
        break;

    case RS_CRC:
        if (b == r->crc) {
            resp_handle(r);
        } else {
            r->bad_crc++;
        }
        r->state = RS_IDLE;
        break;

    default:
        r->state = RS_IDLE;
        break;
    }
}

void msp_resp_init(msp_resp_t* r, osd_dp_t* dp)
{
    if (r == RT_NULL) {
        return;
    }

    memset(r, 0, sizeof(*r));
    r->dp = dp;
}

void msp_resp_set_armed(msp_resp_t* r, bool armed)
{
    if (r != RT_NULL) {
        r->armed = armed;
    }
}

void msp_resp_feed(msp_resp_t* r, const uint8_t* data, rt_size_t len)
{
    rt_size_t i;

    if (r == RT_NULL || data == RT_NULL) {
        return;
    }

    for (i = 0; i < len; i++) {
        resp_byte(r, data[i]);
    }
}
