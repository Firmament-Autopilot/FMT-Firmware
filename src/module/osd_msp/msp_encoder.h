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
#ifndef OSD_MSP_MSP_ENCODER_H__
#define OSD_MSP_MSP_ENCODER_H__

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * MSP v1 frame layout (same as Betaflight src/main/msp/msp_serial.c):
 *
 *   '$' 'M' '>' size cmd payload[size] crc
 *    ^^^^^^^^^  ^^^^ ^^^ ^^^^^^^^^^^^^ ^^^
 *    3 bytes    |    |   |              XOR over size, cmd and payload
 *               |    |   +-- command payload
 *               |    +-- command id, 182 for MSP_DISPLAYPORT
 *               +-- payload length, single byte (no JUMBO extension here)
 *
 * This encoder is pure C (no RT-Thread dependency) so it can be compiled and
 * unit tested on a PC.
 */

#define MSP_V1_CMD_DISPLAYPORT 182u
#define MSP_V1_MAX_PAYLOAD     254u
#define MSP_V1_FRAME_MAX       (6u + MSP_V1_MAX_PAYLOAD)

typedef enum {
    MSP_ENC_OK = 0,
    MSP_ENC_EINVAL = -1,
    MSP_ENC_ENOSPC = -2,
} msp_enc_err_e;

/**
 * @brief Build a complete MSP v1 frame.
 *
 * @param out         Destination buffer.
 * @param out_size    Destination buffer size in bytes.
 * @param cmd         Command id (0..255).
 * @param payload     Command payload, may be NULL when payload_len is 0.
 * @param payload_len Payload length, at most MSP_V1_MAX_PAYLOAD.
 * @return Frame length on success, negative msp_enc_err_e on failure.
 */
int msp_v1_encode(uint8_t* out, size_t out_size, uint8_t cmd,
                  const uint8_t* payload, uint8_t payload_len);

/**
 * @brief Build a MSP_DISPLAYPORT (182) frame.
 *
 * Payload is [subcmd, data...], which is the layout expected by MSP
 * DisplayPort capable VTXs (DJI O3/O4 canvas mode).
 *
 * @return Frame length on success, negative msp_enc_err_e on failure.
 */
int msp_v1_encode_displayport(uint8_t* out, size_t out_size, uint8_t subcmd,
                              const uint8_t* data, uint8_t data_len);

/**
 * @brief XOR checksum used by MSP v1.
 *
 * @param buf Bytes to fold, normally size + cmd + payload.
 * @param len Byte count.
 */
uint8_t msp_v1_checksum(const uint8_t* buf, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* OSD_MSP_MSP_ENCODER_H__ */
