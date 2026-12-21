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

#define MSP_V1_HEADER_SIZE 3u /* '$', 'M', '>' */
#define MSP_V1_TRAILER_SIZE 1u /* checksum */

uint8_t msp_v1_checksum(const uint8_t* buf, size_t len)
{
    uint8_t checksum = 0;

    if (buf == NULL) {
        return 0;
    }

    while (len--) {
        checksum ^= *buf++;
    }

    return checksum;
}

int msp_v1_encode(uint8_t* out, size_t out_size, uint8_t cmd,
                  const uint8_t* payload, uint8_t payload_len)
{
    size_t frame_len;

    if (out == NULL) {
        return MSP_ENC_EINVAL;
    }

    /* A v1 'size' of 255 means JUMBO frame in Betaflight, not supported here. */
    if (payload_len > MSP_V1_MAX_PAYLOAD) {
        return MSP_ENC_EINVAL;
    }

    if (payload_len > 0 && payload == NULL) {
        return MSP_ENC_EINVAL;
    }

    frame_len = MSP_V1_HEADER_SIZE + 2u + payload_len + MSP_V1_TRAILER_SIZE;
    if (out_size < frame_len) {
        return MSP_ENC_ENOSPC;
    }

    out[0] = '$';
    out[1] = 'M';
    out[2] = '>';
    out[3] = payload_len;
    out[4] = cmd;

    if (payload_len > 0) {
        memcpy(&out[5], payload, payload_len);
    }

    /* Checksum covers size, cmd and payload, i.e. everything after the magic. */
    out[5u + payload_len] = msp_v1_checksum(&out[3], 2u + payload_len);

    return (int)frame_len;
}

int msp_v1_encode_displayport(uint8_t* out, size_t out_size, uint8_t subcmd,
                              const uint8_t* data, uint8_t data_len)
{
    size_t frame_len;

    if (out == NULL) {
        return MSP_ENC_EINVAL;
    }

    if (data_len > (MSP_V1_MAX_PAYLOAD - 1u)) {
        return MSP_ENC_EINVAL;
    }

    if (data_len > 0 && data == NULL) {
        return MSP_ENC_EINVAL;
    }

    frame_len = MSP_V1_HEADER_SIZE + 2u + 1u + data_len + MSP_V1_TRAILER_SIZE;
    if (out_size < frame_len) {
        return MSP_ENC_ENOSPC;
    }

    out[0] = '$';
    out[1] = 'M';
    out[2] = '>';
    out[3] = (uint8_t)(data_len + 1u);
    out[4] = (uint8_t)MSP_V1_CMD_DISPLAYPORT;
    out[5] = subcmd;

    if (data_len > 0) {
        memcpy(&out[6], data, data_len);
    }

    out[6u + data_len] = msp_v1_checksum(&out[3], 3u + data_len);

    return (int)frame_len;
}
