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
#ifndef OSD_MSP_OSD_HUD_H__
#define OSD_MSP_OSD_HUD_H__

#include <firmament.h>

#include "module/osd_msp/displayport.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Optional HUD overlay, using the Betaflight font glyphs:
 *   artificial horizon : SYM_AH_BAR9_0..8 (0x80..0x88) + SYM_AH_CENTER* (0x72..0x74)
 *   compass tape       : SYM_HEADING_* (0x18..0x1D)
 *
 * If the VTX font does not contain those glyphs the screen shows garbage, set
 * "hud = false" in the [osd] table to fall back to text only, no reflash needed.
 */

/* Canvas geometry of the overlay. */
#define OSD_HUD_CENTER_ROW        10
#define OSD_HUD_CENTER_COL        26
#define OSD_HUD_COLS              9
#define OSD_HUD_PITCH_DEG_PER_ROW 10.0f

#define OSD_HUD_COMPASS_ROW       6
#define OSD_HUD_COMPASS_LEN       29
#define OSD_HUD_COMPASS_COL       (OSD_HUD_CENTER_COL - (OSD_HUD_COMPASS_LEN / 2))

/* Forget the shadow copy so the next update redraws everything. */
void osd_hud_reset(void);

/* When the frame is not cleared, old horizon cells must be blanked. */
void osd_hud_set_erase(bool enable);

/**
 * @brief Draw/refresh the HUD overlay.
 *
 * @param dp        Displayport channel.
 * @param roll_deg  Roll angle, degrees.
 * @param pitch_deg Pitch angle, degrees (nose up positive).
 * @param yaw_deg   Heading, degrees (0..360, north = 0).
 * @param force     Redraw everything (used by the 2 s full refresh).
 * @return true when at least one cell was written.
 */
bool osd_hud_update(osd_dp_t* dp, float roll_deg, float pitch_deg, float yaw_deg,
                    bool force);

#ifdef __cplusplus
}
#endif

#endif /* OSD_MSP_OSD_HUD_H__ */
