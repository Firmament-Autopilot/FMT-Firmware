#include "dronecan_timesync.h"
#include "dronecan.h"

#include "uavcan.protocol.GlobalTimeSync.h"

/*
 * GlobalTimeSync master (uavcan.protocol.GlobalTimeSync):
 * - a message once a second; previous_transmission_timestamp_usec is the
 *   time the previous one was given to the CAN driver, in systime_now_us(),
 *   0 if there was none in the last MAX_BROADCASTING_PERIOD_MS. The time is
 *   taken just before the frame is written to a free Tx mailbox, so it is
 *   late by the frame time if the bus is busy, not by the queue;
 * - if another master with a lower node id publishes, this one is quiet
 *   until it has been silent for RECOMMENDED_BROADCASTER_TIMEOUT_MS.
 */

#define SYNC_PERIOD_MS 1000

static bool running;
static uint8_t transfer_id;
static uint64_t prev_tx_us;
static uint32_t prev_tx_ms;
static volatile uint32_t other_master_ms;
static volatile bool other_master_seen;

static void handle_time_sync(CanardRxTransfer* transfer)
{
    if (transfer->source_node_id != CANARD_BROADCAST_NODE_ID && transfer->source_node_id < dronecan_get_node_id()) {
        other_master_ms = systime_now_ms();
        other_master_seen = true;
    }
}

bool dronecan_timesync_is_sync_frame(const CanardCANFrame* frame)
{
    uint32_t id = frame->id & CANARD_CAN_EXT_ID_MASK;

    /* message frame, data type id, source node id */
    return running && !(id & 0x80) && ((id >> 8) & 0xFFFF) == UAVCAN_PROTOCOL_GLOBALTIMESYNC_ID
        && (id & 0x7F) == dronecan_get_node_id();
}

void dronecan_timesync_frame_sent(uint64_t timestamp_us)
{
    prev_tx_us = timestamp_us;
    prev_tx_ms = (uint32_t)(timestamp_us / 1000);
}

void dronecan_timesync_loop(uint32_t time_ms)
{
    static uint32_t last_ms;
    static uint8_t buffer[UAVCAN_PROTOCOL_GLOBALTIMESYNC_MAX_SIZE];
    struct uavcan_protocol_GlobalTimeSync msg;

    if (!running || time_ms - last_ms < SYNC_PERIOD_MS) {
        return;
    }
    last_ms = time_ms;

    if (other_master_seen && time_ms - other_master_ms < UAVCAN_PROTOCOL_GLOBALTIMESYNC_RECOMMENDED_BROADCASTER_TIMEOUT_MS) {
        /* a master with a lower node id is active */
        prev_tx_us = 0;
        return;
    }

    if (prev_tx_us != 0 && time_ms - prev_tx_ms > UAVCAN_PROTOCOL_GLOBALTIMESYNC_MAX_BROADCASTING_PERIOD_MS) {
        prev_tx_us = 0;
    }
    msg.previous_transmission_timestamp_usec = prev_tx_us;

    uint16_t len = uavcan_protocol_GlobalTimeSync_encode(&msg, buffer);

    dronecan_broadcast(UAVCAN_PROTOCOL_GLOBALTIMESYNC_SIGNATURE,
                       UAVCAN_PROTOCOL_GLOBALTIMESYNC_ID,
                       &transfer_id,
                       CANARD_TRANSFER_PRIORITY_HIGHEST,
                       buffer,
                       len);
}

bool dronecan_timesync_running(void)
{
    return running;
}

fmt_err_t dronecan_timesync_init(void)
{
    if (running) {
        return FMT_EOK;
    }
    if (!dronecan_is_initialized()) {
        return FMT_ENOSYS;
    }

    FMT_TRY(dronecan_subscribe(UAVCAN_PROTOCOL_GLOBALTIMESYNC_ID, UAVCAN_PROTOCOL_GLOBALTIMESYNC_SIGNATURE, handle_time_sync));

    running = true;

    return FMT_EOK;
}
