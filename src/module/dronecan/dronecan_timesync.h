#ifndef DRONECAN_TIMESYNC_H__
#define DRONECAN_TIMESYNC_H__

#include <firmament.h>

#include "canard.h"

#ifdef __cplusplus
extern "C" {
#endif

/* used by dronecan.c */
void dronecan_timesync_loop(uint32_t time_ms);
bool dronecan_timesync_is_sync_frame(const CanardCANFrame* frame);
void dronecan_timesync_frame_sent(uint64_t timestamp_us);

#ifdef __cplusplus
}
#endif

#endif
