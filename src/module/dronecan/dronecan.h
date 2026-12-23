#ifndef __DRONECAN_H__
#define __DRONECAN_H__
#include <firmament.h>

#include "canard.h"
#include "hal/can/can.h"

#ifdef __cplusplus
extern "C" {
#endif

/* NodeStatus older than this means the node is offline (DroneCAN spec) */
#define DRONECAN_NODE_OFFLINE_TIMEOUT_MS 3000
/* the same node can be on all buses, a frame is sent on each of them */
#define DRONECAN_MAX_BUS_NUM             2

typedef void (*dronecan_handler_t)(CanardRxTransfer* transfer);

struct dronecan_node_info {
    uint32_t last_seen_ms; /* 0: never seen */
    uint32_t uptime_sec;
    uint8_t health;
    uint8_t mode;
    uint16_t vendor_status;
};

/* own NodeStatus, see dronecan_health.c */
struct dronecan_health {
    uint8_t health;         /* UAVCAN_PROTOCOL_NODESTATUS_HEALTH_xxx */
    uint8_t mode;           /* UAVCAN_PROTOCOL_NODESTATUS_MODE_xxx */
    uint16_t vendor_status; /* DRONECAN_HEALTH_xxx bits */
};

fmt_err_t dronecan_init(const char* const can_device_names[], uint8_t bus_num, uint8_t node_id);
bool dronecan_is_initialized(void);
uint8_t dronecan_get_node_id(void);
void dronecan_loop(uint32_t time_ms);

/* Called when the loop should run before its next period: a frame waits for
 * a tx mailbox that became free, or a frame was queued. It can be called in
 * an interrupt, the dronecan task sets it. */
void dronecan_set_wakeup_hook(void (*hook)(void));
/* Receive a broadcast message type in a driver. The handler runs in the
 * dronecan thread. Several handlers can subscribe to the same type. */
fmt_err_t dronecan_subscribe(uint16_t data_type_id, uint64_t data_type_signature, dronecan_handler_t handler);

/* Broadcast a message, can be called from any thread */
int16_t dronecan_broadcast(uint64_t data_type_signature,
                           uint16_t data_type_id,
                           uint8_t* inout_transfer_id,
                           uint8_t priority,
                           const void* payload,
                           uint16_t payload_len);

/* Nodes seen on the bus by their NodeStatus, node_id 1..127 */
const struct dronecan_node_info* dronecan_get_node_info(uint8_t node_id);
bool dronecan_node_is_online(uint8_t node_id);

/* CAN buses used by DroneCAN */
uint8_t dronecan_get_bus_num(void);
const char* dronecan_get_bus_name(uint8_t bus);
fmt_err_t dronecan_get_bus_status(uint8_t bus, struct can_status* status);

/* Own health and mode for the NodeStatus, called once a second. The bsp
 * can replace it, the default is in dronecan_health.c. */
void dronecan_check_health(struct dronecan_health* health);
void dronecan_get_health(struct dronecan_health* health);

/* GlobalTimeSync master, see dronecan_timesync.c */
fmt_err_t dronecan_timesync_init(void);
bool dronecan_timesync_running(void);

#ifdef __cplusplus
}
#endif

#endif
