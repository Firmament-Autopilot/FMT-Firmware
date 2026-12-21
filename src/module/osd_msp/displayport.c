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

#include "module/osd_msp/displayport.h"

/*
 * Frames are queued here and pushed to the UART in small chunks by
 * osd_dp_flush(). This mirrors Betaflight's buffered MSP transmit: the OSD
 * logic never blocks on the UART, so the frame cadence stays even even when the
 * serial driver is polled.
 */
#define DP_TX_RING_SIZE 1024
#define DP_TX_FRAME_QUEUE 64

static uint8_t s_ring[DP_TX_RING_SIZE];
static uint16_t s_ring_head;  /* next write slot */
static uint16_t s_ring_tail;  /* next read slot */
static uint16_t s_ring_count;

/* Frame lengths queued in the same order as their bytes in s_ring. */
static uint16_t s_frame_len[DP_TX_FRAME_QUEUE];
static uint16_t s_frame_cnt;

static uint32_t s_frame_gap_us;

static size_t dp_strnlen(const char* str, size_t max_len)
{
    size_t len = 0;

    while (len < max_len && str[len] != '\0') {
        len++;
    }

    return len;
}

static fmt_err_t dp_write_frame(osd_dp_t* dp, const uint8_t* frame, int frame_len)
{
    int i;

    if (dp == RT_NULL || dp->dev == RT_NULL || frame == RT_NULL || frame_len <= 0) {
        return FMT_EINVAL;
    }

    if ((uint32_t)frame_len > osd_dp_tx_free() || s_frame_cnt >= DP_TX_FRAME_QUEUE) {
        dp->tx_dropped++;
        return FMT_EBUSY;
    }

    for (i = 0; i < frame_len; i++) {
        s_ring[s_ring_head] = frame[i];
        s_ring_head = (uint16_t)((s_ring_head + 1u) % DP_TX_RING_SIZE);
    }

    s_ring_count = (uint16_t)(s_ring_count + (uint16_t)frame_len);
    s_frame_len[s_frame_cnt] = (uint16_t)frame_len;
    s_frame_cnt++;

    dp->tx_frames++;
    dp->tx_bytes += (uint32_t)frame_len;

    return FMT_EOK;
}

uint32_t osd_dp_tx_free(void)
{
    return (uint32_t)(DP_TX_RING_SIZE - s_ring_count);
}

void osd_dp_set_frame_gap(uint32_t gap_us)
{
    s_frame_gap_us = gap_us;
}

void osd_dp_flush(osd_dp_t* dp, uint32_t budget)
{
    uint32_t contig;
    uint32_t chunk;
    uint32_t sent;
    rt_size_t written;

    if (dp == RT_NULL || dp->dev == RT_NULL || budget == 0u || s_frame_cnt == 0u) {
        return;
    }

    /*
     * Send one complete MSP frame at a time, with an optional gap after each
     * frame. Betaflight spreads its elements over scheduler cycles, so its
     * frames never arrive strictly back-to-back; a zero-gap DMA burst can
     * overflow the VTX parser (frames dropped, display updating only rarely).
     * Each write is bounded (<=512 B) so a DMA transfer always finishes inside
     * dp->timeout.
     */
    while (s_frame_cnt > 0u && budget > 0u) {
        uint16_t frame_len = s_frame_len[0];

        if ((uint32_t)frame_len > budget) {
            break;
        }

        sent = 0u;

        while (sent < frame_len) {
            contig = DP_TX_RING_SIZE - s_ring_tail;
            chunk = (uint32_t)frame_len - sent;

            if (chunk > contig) {
                chunk = contig;
            }

            written = rt_device_write(dp->dev, dp->timeout, &s_ring[s_ring_tail], chunk);

            if (written == 0) {
                dp->tx_errors++;
                return;
            }

            s_ring_tail = (uint16_t)((s_ring_tail + written) % DP_TX_RING_SIZE);
            s_ring_count = (uint16_t)(s_ring_count - written);
            budget -= written;
            sent += written;

            if (written < chunk) {
                dp->tx_errors++;
            }
        }

        /* Pop the sent frame length and apply the inter-frame gap. */
        if (s_frame_cnt > 1u) {
            memmove(&s_frame_len[0], &s_frame_len[1],
                    (size_t)(s_frame_cnt - 1u) * sizeof(s_frame_len[0]));
        }
        s_frame_cnt--;

        if (s_frame_gap_us > 0u) {
            systime_udelay(s_frame_gap_us);
        }
    }
}

fmt_err_t osd_dp_init(osd_dp_t* dp, rt_device_t dev, uint8_t rows, uint8_t cols)
{
    if (dp == RT_NULL || dev == RT_NULL) {
        return FMT_EINVAL;
    }

    memset(dp, 0, sizeof(osd_dp_t));
    dp->dev = dev;
    dp->rows = (rows == 0 || rows > OSD_DP_ROWS_MAX) ? OSD_DP_ROWS_MAX : rows;
    dp->cols = (cols == 0 || cols > OSD_DP_COLS_MAX) ? OSD_DP_COLS_MAX : cols;

    return FMT_EOK;
}

fmt_err_t osd_dp_send(osd_dp_t* dp, uint8_t subcmd, const uint8_t* data, uint8_t len)
{
    static uint8_t frame[MSP_V1_FRAME_MAX];
    int frame_len;

    if (dp == RT_NULL) {
        return FMT_EINVAL;
    }

    frame_len = msp_v1_encode_displayport(frame, sizeof(frame), subcmd, data, len);
    if (frame_len < 0) {
        return FMT_EINVAL;
    }

    return dp_write_frame(dp, frame, frame_len);
}

fmt_err_t osd_dp_send_raw(osd_dp_t* dp, uint8_t cmd, const uint8_t* data, uint8_t len)
{
    static uint8_t frame[MSP_V1_FRAME_MAX];
    int frame_len;

    if (dp == RT_NULL) {
        return FMT_EINVAL;
    }

    frame_len = msp_v1_encode(frame, sizeof(frame), cmd, data, len);
    if (frame_len < 0) {
        return FMT_EINVAL;
    }

    return dp_write_frame(dp, frame, frame_len);
}

fmt_err_t osd_dp_heartbeat(osd_dp_t* dp)
{
    return osd_dp_send(dp, OSD_DP_HEARTBEAT, RT_NULL, 0);
}

fmt_err_t osd_dp_release(osd_dp_t* dp)
{
    return osd_dp_send(dp, OSD_DP_RELEASE, RT_NULL, 0);
}

fmt_err_t osd_dp_clear(osd_dp_t* dp)
{
    return osd_dp_send(dp, OSD_DP_CLEAR_SCREEN, RT_NULL, 0);
}

fmt_err_t osd_dp_draw(osd_dp_t* dp)
{
    return osd_dp_send(dp, OSD_DP_DRAW_SCREEN, RT_NULL, 0);
}

fmt_err_t osd_dp_write_string(osd_dp_t* dp, uint8_t row, uint8_t col,
                              uint8_t attr, const char* text)
{
    uint8_t payload[3 + OSD_DP_STR_MAX];
    size_t len;

    if (dp == RT_NULL || text == RT_NULL) {
        return FMT_EINVAL;
    }

    if (row >= dp->rows || col >= dp->cols) {
        return FMT_EINVAL;
    }

    len = dp_strnlen(text, OSD_DP_STR_MAX);
    if (len > (size_t)(dp->cols - col)) {
        len = (size_t)(dp->cols - col);
    }

    payload[0] = row;
    payload[1] = col;
    payload[2] = attr & (OSD_DP_ATTR_BLINK | OSD_DP_ATTR_FONT_MASK);
    memcpy(&payload[3], text, len);

    return osd_dp_send(dp, OSD_DP_WRITE_STRING, payload, (uint8_t)(len + 3u));
}
