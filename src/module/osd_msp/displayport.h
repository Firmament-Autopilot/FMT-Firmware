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
#ifndef OSD_MSP_DISPLAYPORT_H__
#define OSD_MSP_DISPLAYPORT_H__

#include <firmament.h>

#include "module/osd_msp/msp_encoder.h"

#ifdef __cplusplus
extern "C" {
#endif

/* DJI HD canvas (Betaflight OSD_HD_COLS / OSD_HD_ROWS). */
#define OSD_DP_COLS_MAX 53
#define OSD_DP_ROWS_MAX 20

/* Betaflight MSP_OSD_MAX_STRING_LENGTH. */
#define OSD_DP_STR_MAX 30

/*
 * Attribute byte of MSP_DP_WRITE_STRING (wire format):
 *
 *   bit7    : version, must be 0
 *   bit6    : device local blink
 *   bit5..2 : reserved, must be 0
 *   bit1..0 : font page 0..3
 *
 * NOTE: Betaflight display layer also has an "attr" (displayPortSeverity_e |
 * DISPLAYPORT_BLINK(0x80)); displayport_msp.c translates it into the byte
 * below. We build the wire byte directly, so 0x40 (not 0x80) means blink.
 */
#define OSD_DP_ATTR_BLINK     (1u << 6)
#define OSD_DP_ATTR_FONT_MASK 0x03u

typedef enum {
    OSD_DP_HEARTBEAT = 0,
    OSD_DP_RELEASE = 1,
    OSD_DP_CLEAR_SCREEN = 2,
    OSD_DP_WRITE_STRING = 3,
    OSD_DP_DRAW_SCREEN = 4,
    OSD_DP_OPTIONS = 5,
    OSD_DP_SYS = 6,
} osd_dp_subcmd_e;

typedef struct {
    rt_device_t dev;
    uint8_t rows;
    uint8_t cols;

    /*
     * Passed to rt_device_write() as 'pos'. Only meaningful when the device is
     * opened with RT_DEVICE_FLAG_DMA_TX, where it is the completion timeout in
     * ticks; 0 means "do not wait" and requires the frame buffer to stay alive.
     */
    uint32_t timeout;

    uint32_t tx_frames;
    uint32_t tx_bytes;
    uint32_t tx_errors;
    uint32_t tx_dropped;
} osd_dp_t;

/**
 * @brief Initialize a displayport channel.
 *
 * @param dp   Channel handle.
 * @param dev  Opened serial device.
 * @param rows Canvas rows, clamped to OSD_DP_ROWS_MAX when 0 or too large.
 * @param cols Canvas columns, clamped to OSD_DP_COLS_MAX when 0 or too large.
 */
fmt_err_t osd_dp_init(osd_dp_t* dp, rt_device_t dev, uint8_t rows, uint8_t cols);

/**
 * @brief Free bytes in the transmit queue.
 */
uint32_t osd_dp_tx_free(void);

/**
 * @brief Push at most @p budget queued bytes to the UART.
 *
 * Called regularly from the OSD thread; writes are small so the caller is never
 * blocked for long. Mirrors Betaflight's buffered MSP transmit.
 */
void osd_dp_flush(osd_dp_t* dp, uint32_t budget);

/*
 * Optional inter-frame gap in microseconds. Betaflight spreads its elements
 * over scheduler cycles, so its MSP frames never arrive strictly back-to-back;
 * a zero-gap DMA burst can overflow the VTX parser.
 */
void osd_dp_set_frame_gap(uint32_t gap_us);

/**
 * @brief Send one MSP_DISPLAYPORT frame.
 *
 * @param dp     Channel handle.
 * @param subcmd One of osd_dp_subcmd_e.
 * @param data   Sub command payload, may be NULL.
 * @param len    Payload length.
 */
fmt_err_t osd_dp_send(osd_dp_t* dp, uint8_t subcmd, const uint8_t* data, uint8_t len);

/* Convenience wrappers for the sub commands without payload. */
fmt_err_t osd_dp_heartbeat(osd_dp_t* dp);

/* Send one raw MSP v1 frame with an arbitrary command id (VTX replies). */
fmt_err_t osd_dp_send_raw(osd_dp_t* dp, uint8_t cmd, const uint8_t* data, uint8_t len);
fmt_err_t osd_dp_release(osd_dp_t* dp);
fmt_err_t osd_dp_clear(osd_dp_t* dp);
fmt_err_t osd_dp_draw(osd_dp_t* dp);

/**
 * @brief Write a text at (row, col).
 *
 * Out of range coordinates are rejected; text is truncated to OSD_DP_STR_MAX
 * characters and to the remaining canvas width.
 *
 * @param attr Wire attribute byte, see OSD_DP_ATTR_*.
 */
fmt_err_t osd_dp_write_string(osd_dp_t* dp, uint8_t row, uint8_t col,
                              uint8_t attr, const char* text);

#ifdef __cplusplus
}
#endif

#endif /* OSD_MSP_DISPLAYPORT_H__ */
