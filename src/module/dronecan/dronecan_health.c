#include "dronecan.h"

#include "module/sensor/sensor_hub.h"
#include "uavcan.protocol.NodeStatus.h"

/*
 * Default health of this node for its NodeStatus:
 * - INITIALIZATION mode for the first BOOT_TIME_MS, health OK;
 * - ERROR if imu0 has no data for SENSOR_TIMEOUT_MS;
 * - WARNING if mag0 or the baro has no data for SENSOR_TIMEOUT_MS, or a
 *   DroneCAN bus has a fault (see bus_has_fault(); a bus with no other
 *   node on it is not a fault).
 * A topic that is not advertised on the target is not checked. The reasons
 * are the DRONECAN_HEALTH_xxx bits of vendor_specific_status_code.
 * A bsp can replace dronecan_check_health() with its own checks.
 */

#define BOOT_TIME_MS              5000
#define SENSOR_TIMEOUT_MS         500
#define BUS_RX_TIMEOUT_MS         DRONECAN_NODE_OFFLINE_TIMEOUT_MS
#define BUS_FAULT_HOLD_MS         3000

#define DRONECAN_HEALTH_IMU0      (1 << 0)
#define DRONECAN_HEALTH_MAG0      (1 << 1)
#define DRONECAN_HEALTH_BARO      (1 << 2)
#define DRONECAN_HEALTH_BUS(_bus) (1 << (4 + (_bus)))

MCN_DECLARE(sensor_imu0);
MCN_DECLARE(sensor_mag0);
MCN_DECLARE(sensor_baro);

/* the sensor topics start with uint32_t timestamp_ms */
static bool topic_is_stale(McnHub_t hub, uint32_t now)
{
    uint32_t buffer[16];
    fmt_err_t err;

    if (hub->obj_size > sizeof(buffer)) {
        return false;
    }

    err = mcn_copy_from_hub(hub, buffer);
    if (err == FMT_ERROR) {
        /* not advertised: not used on this target */
        return false;
    }
    if (err != FMT_EOK) {
        /* advertised, never published */
        return true;
    }

    /* signed: the topic can be newer than now */
    return (int32_t)(now - buffer[0]) > SENSOR_TIMEOUT_MS;
}

/*
 * A bus with no other node is not a fault: nobody acknowledges our frames, the
 * transmit error counter goes to 128 and stays there (an acknowledgement error
 * does not count when error passive), the bus stays error passive, nothing is
 * received and the receive error counter stays 0.
 * It is a fault, for BUS_FAULT_HOLD_MS after it was seen, when
 * - the bus is bus off;
 * - the receive error counter went up (frames are corrupted, wrong bit rate);
 * - the transmit error counter went up while error passive already (an error
 *   other than no acknowledgement);
 * - the bus is error passive although other nodes were heard on it.
 * The counters, not their values, are checked: with no traffic the receive
 * error counter stays where the last error left it.
 */
static bool bus_has_fault(uint8_t bus, const struct can_status* status, uint32_t now)
{
    static struct can_status last[DRONECAN_MAX_BUS_NUM];
    static uint32_t last_rx_ms[DRONECAN_MAX_BUS_NUM];
    static uint32_t fault_ms[DRONECAN_MAX_BUS_NUM];
    static bool rx_seen[DRONECAN_MAX_BUS_NUM];
    static bool fault_seen[DRONECAN_MAX_BUS_NUM];
    bool fault = false;

    if (bus >= DRONECAN_MAX_BUS_NUM) {
        return false;
    }

    if (status->rx_frames != last[bus].rx_frames) {
        last_rx_ms[bus] = now;
        rx_seen[bus] = true;
    }

    if (status->state == CAN_STATE_BUSOFF) {
        fault = true;
    } else if (status->rx_err_cnt > last[bus].rx_err_cnt) {
        fault = true;
    } else if (status->state == CAN_STATE_PASSIVE) {
        if (last[bus].tx_err_cnt >= 128 && status->tx_err_cnt > last[bus].tx_err_cnt) {
            fault = true;
        } else if (rx_seen[bus] && now - last_rx_ms[bus] < BUS_RX_TIMEOUT_MS) {
            fault = true;
        }
    }
    last[bus] = *status;

    if (fault) {
        fault_ms[bus] = now;
        fault_seen[bus] = true;
    }

    return fault_seen[bus] && now - fault_ms[bus] < BUS_FAULT_HOLD_MS;
}

RT_WEAK void dronecan_check_health(struct dronecan_health* health)
{
    uint32_t now = systime_now_ms();
    struct can_status status;

    health->health = UAVCAN_PROTOCOL_NODESTATUS_HEALTH_OK;
    health->mode = UAVCAN_PROTOCOL_NODESTATUS_MODE_OPERATIONAL;
    health->vendor_status = 0;

    if (now < BOOT_TIME_MS) {
        health->mode = UAVCAN_PROTOCOL_NODESTATUS_MODE_INITIALIZATION;
        return;
    }

    if (topic_is_stale(MCN_HUB(sensor_imu0), now)) {
        health->vendor_status |= DRONECAN_HEALTH_IMU0;
    }
    if (topic_is_stale(MCN_HUB(sensor_mag0), now)) {
        health->vendor_status |= DRONECAN_HEALTH_MAG0;
    }
    if (topic_is_stale(MCN_HUB(sensor_baro), now)) {
        health->vendor_status |= DRONECAN_HEALTH_BARO;
    }
    for (uint8_t bus = 0; bus < dronecan_get_bus_num(); bus++) {
        if (dronecan_get_bus_status(bus, &status) == FMT_EOK && bus_has_fault(bus, &status, now)) {
            health->vendor_status |= DRONECAN_HEALTH_BUS(bus);
        }
    }

    if (health->vendor_status & DRONECAN_HEALTH_IMU0) {
        health->health = UAVCAN_PROTOCOL_NODESTATUS_HEALTH_ERROR;
    } else if (health->vendor_status) {
        health->health = UAVCAN_PROTOCOL_NODESTATUS_HEALTH_WARNING;
    }
}
