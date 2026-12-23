#include <firmament.h>

#include "dronecan.h"
#include "dronecan_dna.h"

/*
 * Shell command:
 *   dronecan            nodes seen on the bus and the allocation table
 *   dronecan dna-clear  forget all node id allocations
 */

static void show_nodes(void)
{
    uint8_t uid[16];
    struct dronecan_health health;
    struct can_status status;
    static const char* state_name[] = { "active", "passive", "bus-off" };

    dronecan_get_health(&health);
    printf("node id %d, health %d, mode %d, status 0x%04x, allocation server %s, time sync %s\n",
           dronecan_get_node_id(),
           health.health,
           health.mode,
           health.vendor_status,
           dronecan_dna_server_running() ? "on" : "off",
           dronecan_timesync_running() ? "on" : "off");

    printf("bus   device  state    tec  rec  tx         rx         rx_overflow  tx_timeout\n");
    for (uint8_t bus = 0; bus < dronecan_get_bus_num(); bus++) {
        if (dronecan_get_bus_status(bus, &status) != FMT_EOK) {
            printf("%3d   %-6s  -\n", bus, dronecan_get_bus_name(bus));
            continue;
        }
        printf("%3d   %-6s  %-7s  %3d  %3d  %-9u  %-9u  %-11u  %u\n",
               bus,
               dronecan_get_bus_name(bus),
               status.state <= CAN_STATE_BUSOFF ? state_name[status.state] : "?",
               status.tx_err_cnt,
               status.rx_err_cnt,
               (unsigned)status.tx_frames,
               (unsigned)status.rx_frames,
               (unsigned)status.rx_overflow,
               (unsigned)status.tx_timeout);
    }

    printf("node  state    uptime  health  mode  allocated unique id\n");

    for (uint8_t id = CANARD_MIN_NODE_ID; id <= CANARD_MAX_NODE_ID; id++) {
        const struct dronecan_node_info* info = dronecan_get_node_info(id);
        bool allocated = dronecan_dna_get_entry(id, uid);

        if (info == NULL || (info->last_seen_ms == 0 && !allocated)) {
            continue;
        }

        printf("%4d  %-7s", id, info->last_seen_ms == 0 ? "-" : (dronecan_node_is_online(id) ? "online" : "offline"));
        if (info->last_seen_ms != 0) {
            printf(" %7u  %6d  %4d", (unsigned)info->uptime_sec, info->health, info->mode);
        } else {
            printf(" %7s  %6s  %4s", "-", "-", "-");
        }
        if (allocated) {
            printf("  ");
            for (uint8_t i = 0; i < 16; i++) {
                printf("%02x", uid[i]);
            }
        }
        printf("\n");
    }
}

int cmd_dronecan(int argc, char** argv)
{
    if (!dronecan_is_initialized()) {
        printf("dronecan is not running\n");
        return EXIT_FAILURE;
    }

    if (argc == 1) {
        show_nodes();
        return EXIT_SUCCESS;
    }

    if (argc == 2 && strcmp(argv[1], "dna-clear") == 0) {
        if (dronecan_dna_clear() != FMT_EOK) {
            printf("allocation server is off\n");
            return EXIT_FAILURE;
        }
        printf("allocation table cleared\n");
        return EXIT_SUCCESS;
    }

    printf("usage: dronecan [dna-clear]\n");
    return EXIT_FAILURE;
}
FINSH_FUNCTION_EXPORT_ALIAS(cmd_dronecan, __cmd_dronecan, DroneCAN nodes and allocation table);
