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
#ifndef OSD_MSP_OSD_MSP_H__
#define OSD_MSP_OSD_MSP_H__

#include <firmament.h>

#include "module/config/osd_config.h"
#include "module/osd_msp/displayport.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Thread priority is OSD_THREAD_PRIORITY, defined in fmt_def.h. */
#define OSD_MSP_THREAD_STACK 4096
#define OSD_MSP_THREAD_TICK  5

/**
 * @brief Start the OSD output.
 *
 * Opens the configured serial device, configures its baudrate and creates the
 * OSD thread. Called by osd_toml_config() once the [osd] table has been parsed.
 *
 * @param config Parsed configuration, copied internally.
 */
fmt_err_t osd_msp_init(const osd_config_t* config);

bool osd_msp_is_running(void);

/* Displayport channel, mainly for statistics (tx_frames/tx_bytes/tx_errors). */
const osd_dp_t* osd_msp_get_dp(void);

#ifdef __cplusplus
}
#endif

#endif /* OSD_MSP_OSD_MSP_H__ */
