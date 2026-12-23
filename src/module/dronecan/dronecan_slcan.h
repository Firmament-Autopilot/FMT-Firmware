#ifndef DRONECAN_SLCAN_H__
#define DRONECAN_SLCAN_H__

#include <firmament.h>

#include "canard.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * SLCAN (Lawicel) on a serial / USB device, as ArduPilot: a PC tool (DroneCAN
 * GUI Tool, pydronecan) sees and sends the frames of one DroneCAN bus,
 * selected by the parameter CAN_SLCAN_CPORT (0: off, 1: first bus, 2:
 * second bus), read when the host opens the channel ('O').
 * - frames received on the bus and the frames this node sends on it go to
 *   the host (with a millisecond timestamp);
 * - frames from the host are sent on the bus and also given to this node.
 * The DroneCAN node keeps running all the time.
 */

#define DRONECAN_SLCAN_NO_BUS 0xFF

fmt_err_t dronecan_slcan_init(const char* dev_name);

/* for dronecan.c, in the DroneCAN thread */
uint8_t dronecan_slcan_bus(void);
void dronecan_slcan_report(uint8_t bus, const CanardCANFrame* frame);
bool dronecan_slcan_peek_tx(CanardCANFrame* frame);
void dronecan_slcan_pop_tx(void);

#ifdef __cplusplus
}
#endif

#endif
