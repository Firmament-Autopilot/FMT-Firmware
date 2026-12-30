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
#include <stdlib.h>
#include <string.h>

#include "hal/serial/serial.h"
#include "module/osd_msp/msp_responder.h"
#include "module/osd_msp/osd_hud.h"
#include "module/osd_msp/osd_items.h"
#include "module/osd_msp/osd_msp.h"


static osd_dp_t s_dp;
static msp_resp_t s_resp;
static osd_config_t s_cfg;
static rt_thread_t s_thread = RT_NULL;
static bool s_running = false;
static bool s_first_frame_logged = false;
static uint32_t s_max_refresh_us;
static uint32_t s_last_stat_ms;
static uint32_t s_last_clear_ms;
static volatile bool s_paused = false;
static uint32_t s_rx_bytes;
static uint32_t s_rx_requests;
static bool s_rxlog;
static uint32_t s_rxlog_left;
static uint32_t s_frame_skipped;
#define OSD_OVERLAY_MAX 8
static uint32_t s_dp_timeout;
static char s_overlay_text[OSD_OVERLAY_MAX][OSD_DP_STR_MAX + 1];
static uint8_t s_overlay_row[OSD_OVERLAY_MAX];
static uint8_t s_overlay_col[OSD_OVERLAY_MAX];
static uint8_t s_overlay_count;

static uint32_t period_ms(uint8_t hz)
{
    if (hz == 0) {
        hz = 10;
    }

    return 1000u / (uint32_t)hz;
}

static void osd_draw_test_pattern(void)
{
    if (!s_cfg.test_pattern) {
        return;
    }

    osd_dp_write_string(&s_dp, 0, 0, 0, "OSD TEST 1234");
    osd_dp_write_string(&s_dp, 1, 0, 0, "XXXXXXXXXXXXXXXXXXXX");
    osd_dp_write_string(&s_dp, 2, 0, 0, "YYYYYYYYYYYYYYYYYYYY");
}

static void osd_draw_overlay(void)
{
    uint8_t i;

    for (i = 0; i < s_overlay_count; i++) {
        osd_dp_write_string(&s_dp, s_overlay_row[i], s_overlay_col[i], 0, s_overlay_text[i]);
    }
}

/*
 * Betaflight-compatible frame, see displayport_msp.c + osd.c:
 *   heartbeat -> CLEAR -> every element -> HUD -> DRAW
 * sent at osdConfig framerate (12 Hz). Frames are queued and drained by
 * osd_dp_flush(); if the queue is too full the frame is skipped instead of
 * blocking, which keeps the cadence even.
 */
static void osd_refresh_full(void)
{
    uint8_t i;

    osd_dp_heartbeat(&s_dp);
    osd_items_update();

    osd_dp_clear(&s_dp);

    for (i = 0; i < osd_items_count(); i++) {
        const osd_item_t* item = osd_items_get(i);

        if (item == RT_NULL || !item->enabled) {
            continue;
        }

        osd_dp_write_string(&s_dp, item->row, item->col, item->attr, item->text);
    }

    osd_items_commit();

    if (s_cfg.hud) {
        float roll_deg;
        float pitch_deg;
        float yaw_deg;

        if (osd_items_get_attitude(&roll_deg, &pitch_deg, &yaw_deg)) {
            osd_hud_update(&s_dp, roll_deg, pitch_deg, yaw_deg, true);
        }
    }

    osd_draw_overlay();
    osd_dp_draw(&s_dp);

    /*
     * Betaflight behaviour: the whole frame is pushed into the transmit buffer
     * in one go (serialWriteBufNoFlush + flush). Sending it as one burst keeps
     * the CLEAR..DRAW byte stream continuous, which avoids the stutter-flicker
     * of small periodic drains.
     */
    osd_dp_flush(&s_dp, 1024u);
}

/*
 * Exact replica of the 2026-11-17 build: only changed elements are written, a
 * full clear + full rewrite happens every two seconds, no HUD and an
 * out-of-frame heartbeat every heartbeat-ms. Selected with "legacy = true".
 */
static void osd_refresh_legacy(void)
{
    uint32_t now = systime_now_ms();
    bool full = false;
    bool sent_any = false;
    uint8_t i;

    osd_items_update();

    /*
     * Partial updates with an optional periodic CLEAR. clear-interval-s = 0
     * disables the clear entirely (best for flicker), larger values trade an
     * occasional blink for a guaranteed reset of DJI's character budget.
     */
    if (s_cfg.clear_interval_s > 0
        && (s_last_clear_ms == 0
            || (now - s_last_clear_ms) >= (uint32_t)s_cfg.clear_interval_s * 1000u)) {
        s_last_clear_ms = now;
        full = true;
        osd_items_invalidate();

        if (osd_dp_clear(&s_dp) == FMT_EOK) {
            sent_any = true;
        }
    }

    for (i = 0; i < osd_items_count(); i++) {
        const osd_item_t* item = osd_items_get(i);

        if (item == RT_NULL || !item->enabled || !item->dirty) {
            continue;
        }

        if (osd_dp_write_string(&s_dp, item->row, item->col, item->attr, item->text) == FMT_EOK) {
            sent_any = true;
        }
    }

    osd_items_commit();

    if (s_cfg.hud) {
        float roll_deg;
        float pitch_deg;
        float yaw_deg;

        if (osd_items_get_attitude(&roll_deg, &pitch_deg, &yaw_deg)) {
            if (osd_hud_update(&s_dp, roll_deg, pitch_deg, yaw_deg, full)) {
                sent_any = true;
            }
        }
    }

    osd_draw_overlay();

    if (sent_any) {
        osd_dp_draw(&s_dp);
    }
}

static void osd_refresh(void)
{
    if (s_cfg.legacy) {
        osd_refresh_legacy();
    } else {
        osd_refresh_full();
    }
}

/* Drain the UART RX side: shows whether the VTX talks back at all. */
static void osd_rx_poll(void)
{
    uint8_t buf[64];
    rt_size_t n;
    rt_size_t i;

    if (s_dp.dev == RT_NULL) {
        return;
    }

    n = rt_device_read(s_dp.dev, 0, buf, sizeof(buf));
    if (n == 0) {
        return;
    }

    s_rx_bytes += n;

    for (i = 0; i + 2 < n; i++) {
        if (buf[i] == '$' && (buf[i + 1] == 'M' || buf[i + 1] == 'X') && buf[i + 2] == '<') {
            s_rx_requests++;

            if (s_rxlog) {
                s_rxlog_left = 256;
            }
        }
    }

    msp_resp_set_armed(&s_resp, osd_items_get_armed());
    msp_resp_feed(&s_resp, buf, n);

    if (s_rxlog && s_rxlog_left > 0) {
        uint32_t left = s_rxlog_left;

        printf("[OSD] rx %u:", (unsigned)n);

        for (i = 0; i < n && left > 0; i++, left--) {
            printf(" %02X", buf[i]);
        }

        printf("\n");
        s_rxlog_left = left;
    }
}

static void osd_thread_entry(void* parameter)
{
    uint32_t refresh_ms = period_ms(s_cfg.refresh_hz);
    uint32_t last_refresh = systime_now_ms();
    uint32_t last_hb = 0;
    uint32_t hb_ms = (s_cfg.heartbeat_ms == 0) ? 500u : s_cfg.heartbeat_ms;

    (void)parameter;

    osd_items_init();
    osd_items_apply_config(s_cfg.items, OSD_ITEM_COUNT, s_cfg.rows, s_cfg.cols);

    while (1) {
        uint32_t now = systime_now_ms();

        if (s_paused || s_cfg.legacy) {
            /* Legacy mode and paused debugging rely on an out-of-frame heartbeat. */
            if ((now - last_hb) >= hb_ms) {
                osd_dp_heartbeat(&s_dp);
                last_hb = now;
            }
        }

        if (!s_paused && (now - last_refresh) >= refresh_ms) {
            uint32_t start_us = systime_now_us();
            uint32_t cost_us;

            last_refresh = now;
            osd_refresh();

            cost_us = systime_now_us() - start_us;
            if (cost_us > s_max_refresh_us) {
                s_max_refresh_us = cost_us;
            }

            /* One shot log so a failed link can be told apart from a blank OSD. */
            if (!s_first_frame_logged && s_dp.tx_frames > 0) {
                s_first_frame_logged = true;
            }

            if (s_cfg.debug && (now - s_last_stat_ms) >= 5000u) {
                s_last_stat_ms = now;
                printf("[OSD] tx %u frames, %u bytes, %u errors, max %u us/refresh\n",
                       (unsigned)s_dp.tx_frames,
                       (unsigned)s_dp.tx_bytes,
                       (unsigned)s_dp.tx_errors,
                       (unsigned)s_max_refresh_us);
            }
        }

        if (!s_cfg.legacy) {
            osd_rx_poll();
        }

        sys_msleep(OSD_MSP_THREAD_TICK);
    }
}

fmt_err_t osd_msp_init(const osd_config_t* config)
{
    rt_device_t dev;
    serial_dev_t serial_dev;

    if (config == RT_NULL) {
        return FMT_EINVAL;
    }

    if (s_running) {
        return FMT_EOK;
    }

    s_cfg = *config;

    if (!s_cfg.enable) {
        printf("[OSD] disabled by config\n");
        return FMT_EOK;
    }

    dev = rt_device_find(s_cfg.device);
    if (dev == RT_NULL) {
        printf("[OSD] device %s not found\n", s_cfg.device);
        return FMT_EINVAL;
    }

    serial_dev = (serial_dev_t)dev;

    if (serial_dev->config.baud_rate != s_cfg.baudrate) {
        struct serial_configure pconfig = serial_dev->config;

        pconfig.baud_rate = s_cfg.baudrate;

        if (rt_device_control(dev, RT_DEVICE_CTRL_CONFIG, &pconfig) != RT_EOK) {
            printf("[OSD] fail to set %s to %u baud\n", s_cfg.device, (unsigned)s_cfg.baudrate);
            return FMT_ERROR;
        }
    }

    /*
     * legacy = exact replica of the 2026-11-17 build: TX only, opened WRONLY.
     * Normal mode uses DMA TX: the polled path busy-waits for every byte
     * (measured up to 55 ms per frame) and starves the frame cadence.
     * Neither path uses RT_DEVICE_FLAG_STREAM, the driver would insert '\r'
     * before every '\n' and corrupt binary MSP frames.
     */
    if (s_cfg.legacy) {
        if (rt_device_open(dev, RT_DEVICE_OFLAG_WRONLY) != RT_EOK) {
            printf("[OSD] fail to open %s\n", s_cfg.device);
            return FMT_ERROR;
        }
    } else {
        rt_uint16_t flags = RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX;

        if (s_cfg.dma_tx) {
            flags |= RT_DEVICE_FLAG_DMA_TX;
        }

        if (rt_device_open(dev, flags) != RT_EOK) {
            printf("[OSD] DMA TX open failed, falling back to polled\n");

            if (rt_device_open(dev, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX) != RT_EOK) {
                printf("[OSD] fail to open %s\n", s_cfg.device);
                return FMT_ERROR;
            }

            flags = RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX;
        }

        s_dp_timeout = (flags & RT_DEVICE_FLAG_DMA_TX) ? 50u : 0u;
    }

    if (osd_dp_init(&s_dp, dev, s_cfg.rows, s_cfg.cols) != FMT_EOK) {
        rt_device_close(dev);
        return FMT_ERROR;
    }

    s_dp.timeout = s_dp_timeout;
    msp_resp_init(&s_resp, &s_dp);
    osd_dp_set_frame_gap(s_cfg.frame_gap_us);
    osd_hud_set_erase(!s_cfg.clear_each_frame);

    s_thread = rt_thread_create("osd", osd_thread_entry, RT_NULL, OSD_MSP_THREAD_STACK, OSD_THREAD_PRIORITY, OSD_MSP_THREAD_TICK);
    if (s_thread == RT_NULL) {
        rt_device_close(dev);
        return FMT_ENOMEM;
    }

    rt_thread_startup(s_thread);
    s_running = true;

    printf("[OSD] MSP DisplayPort on %s @%u, %ux%u, %u Hz\n", s_cfg.device, (unsigned)s_cfg.baudrate, (unsigned)s_cfg.cols, (unsigned)s_cfg.rows, (unsigned)(s_cfg.refresh_hz == 0 ? 10 : s_cfg.refresh_hz));

    return FMT_EOK;
}

bool osd_msp_is_running(void)
{
    return s_running;
}

const osd_dp_t* osd_msp_get_dp(void)
{
    return &s_dp;
}
/* Debug shell, e.g. "osd pause", "osd clear", "osd options 1", "osd stat". */
static int cmd_osd(int argc, char** argv)
{
    if (argc < 2) {
        printf("usage: osd <pause|resume|clear|stat|options N|text R C STR>\n");
        return 0;
    }

    if (strcmp(argv[1], "pause") == 0) {
        s_paused = true;
        printf("osd paused\n");
    } else if (strcmp(argv[1], "resume") == 0) {
        s_paused = false;
        printf("osd resumed\n");
    } else if (strcmp(argv[1], "hb") == 0) {
        osd_dp_heartbeat(&s_dp);
        osd_dp_draw(&s_dp);
        printf("heartbeat sent\n");
    } else if (strcmp(argv[1], "clear") == 0) {
        osd_dp_clear(&s_dp);
        osd_dp_draw(&s_dp);
        printf("clear sent\n");
    } else if (strcmp(argv[1], "options") == 0 && argc >= 3) {
        uint8_t value = (uint8_t)atoi(argv[2]);

        osd_dp_send(&s_dp, OSD_DP_OPTIONS, &value, 1);
        osd_dp_draw(&s_dp);
        printf("options %u sent\n", (unsigned)value);
    } else if (strcmp(argv[1], "text") == 0 && argc >= 5) {
        int row = atoi(argv[2]);
        int col = atoi(argv[3]);

        osd_dp_write_string(&s_dp, (uint8_t)row, (uint8_t)col, 0, argv[4]);
        osd_dp_draw(&s_dp);
        printf("text %d %d '%s' sent\n", row, col, argv[4]);
    } else if (strcmp(argv[1], "rxlog") == 0) {
        s_rxlog = true;
        s_rxlog_left = 512;
        printf("rxlog on (%u bytes so far, %u requests)\n",
               (unsigned)s_rx_bytes,
               (unsigned)s_rx_requests);
    } else if (strcmp(argv[1], "rxstat") == 0) {
        printf("rx bytes=%u requests=%u\n",
               (unsigned)s_rx_bytes,
               (unsigned)s_rx_requests);
    } else if (strcmp(argv[1], "point") == 0 && argc >= 5) {
        if (s_overlay_count >= OSD_OVERLAY_MAX) {
            s_overlay_count = 0;
        }

        s_overlay_row[s_overlay_count] = (uint8_t)atoi(argv[2]);
        s_overlay_col[s_overlay_count] = (uint8_t)atoi(argv[3]);
        strncpy(s_overlay_text[s_overlay_count], argv[4], OSD_DP_STR_MAX);
        s_overlay_text[s_overlay_count][OSD_DP_STR_MAX] = '\0';
        printf("overlay[%u] '%s' at (%d,%d)\n", (unsigned)s_overlay_count, s_overlay_text[s_overlay_count], (int)s_overlay_row[s_overlay_count], (int)s_overlay_col[s_overlay_count]);
        s_overlay_count++;
    } else if (strcmp(argv[1], "pointoff") == 0) {
        s_overlay_count = 0;
        printf("overlay cleared\n");
    } else if (strcmp(argv[1], "blank") == 0 && argc >= 5) {
        int row = atoi(argv[2]);
        int col = atoi(argv[3]);
        int count = atoi(argv[4]);
        char spaces[OSD_DP_STR_MAX + 1];
        int i;

        if (count > OSD_DP_STR_MAX) {
            count = OSD_DP_STR_MAX;
        }
        if (count < 0) {
            count = 0;
        }
        for (i = 0; i < count; i++) {
            spaces[i] = ' ';
        }
        spaces[count] = '\0';
        osd_dp_write_string(&s_dp, (uint8_t)row, (uint8_t)col, 0, spaces);
        osd_dp_draw(&s_dp);
        printf("blank %d chars at (%d,%d)\n", count, row, col);
    } else if (strcmp(argv[1], "stat") == 0) {
        printf("dev=%s baud=%u %ux%u %uHz hud=%d paused=%d\n",
               s_cfg.device,
               (unsigned)s_cfg.baudrate,
               (unsigned)s_cfg.cols,
               (unsigned)s_cfg.rows,
               (unsigned)(s_cfg.refresh_hz == 0 ? 10 : s_cfg.refresh_hz),
               (int)s_cfg.hud,
               (int)s_paused);
        printf("tx frames=%u bytes=%u errors=%u dropped=%u skipped=%u max_refresh=%u us\n",
               (unsigned)s_dp.tx_frames,
               (unsigned)s_dp.tx_bytes,
               (unsigned)s_dp.tx_errors,
               (unsigned)s_dp.tx_dropped,
               (unsigned)s_frame_skipped,
               (unsigned)s_max_refresh_us);
        printf("rx bytes=%u requests=%u msp_req=%u last_cmd=%u bad_crc=%u canvas=%ux%u\n",
               (unsigned)s_rx_bytes,
               (unsigned)s_rx_requests,
               (unsigned)s_resp.requests,
               (unsigned)s_resp.last_cmd,
               (unsigned)s_resp.bad_crc,
               (unsigned)s_dp.cols,
               (unsigned)s_dp.rows);
    } else {
        printf("unknown osd command: %s\n", argv[1]);
    }

    return 0;
}
FINSH_FUNCTION_EXPORT_ALIAS(cmd_osd, __cmd_osd, osd debug commands);