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
#ifndef E83_FMTIO_PROTOCOL_H__
#define E83_FMTIO_PROTOCOL_H__

#include <stdint.h>

/* Keep the E83 extensions out of the shared PWM protocol. */
#define IO_CODE_CONFIG_DSHOT       0x09U
#define IO_CODE_CTRL_DSHOT         0x0AU
#define IO_CODE_W_DSHOT            0x0BU
#define E83_IO_CODE_OUTPUT_ACK     0x0CU
#define E83_IO_CAPABILITY_COMMAND  0xFFU
#define E83_IO_CAPABILITY_SIGNATURE "E83_ACK?"

typedef struct {
    uint16_t sequence;
    uint8_t signature[8];
} e83_output_capability_request_t;

typedef struct {
    uint16_t value;
    uint16_t sequence;
} e83_output_request_t;

typedef struct {
    uint16_t sequence;
    uint8_t command;
    uint8_t result;
} e83_output_ack_t;

#endif
