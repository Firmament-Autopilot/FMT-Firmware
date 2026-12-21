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
#ifndef OSD_MSP_RESPONDER_H__
#define OSD_MSP_RESPONDER_H__

#include <firmament.h>

#include "module/osd_msp/displayport.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Betaflight answers these on the displayport UART; HD VTXs expect them. */
#define MSP_CMD_API_VERSION   1
#define MSP_CMD_FC_VARIANT    2
#define MSP_CMD_FC_VERSION    3
#define MSP_CMD_STATUS        101
#define MSP_CMD_OSD_CONFIG   84
#define MSP_CMD_SET_OSD_CANVAS 188
#define MSP_CMD_OSD_CANVAS    189

typedef struct {
    osd_dp_t* dp;
    bool armed;

    /* request parser */
    uint8_t state;
    uint8_t size;
    uint8_t cmd;
    uint8_t idx;
    uint8_t payload[64];
    uint8_t crc;

    /* diagnostics */
    uint32_t requests;
    uint32_t bad_crc;
    uint8_t last_cmd;
} msp_resp_t;

/**
 * @brief Initialize the responder.
 *
 * Canvas size announced by the VTX (MSP_SET_OSD_CANVAS) is applied to dp->cols
 * and dp->rows, like Betaflight does.
 */
void msp_resp_init(msp_resp_t* r, osd_dp_t* dp);

/**
 * @brief Feed received UART bytes; replies are sent through dp.
 */
void msp_resp_feed(msp_resp_t* r, const uint8_t* data, rt_size_t len);

void msp_resp_set_armed(msp_resp_t* r, bool armed);

#ifdef __cplusplus
}
#endif

#endif /* OSD_MSP_RESPONDER_H__ */
