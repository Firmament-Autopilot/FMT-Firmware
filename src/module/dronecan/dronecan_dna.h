#ifndef DRONECAN_DNA_H__
#define DRONECAN_DNA_H__

#include <firmament.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* allocation table, one line per node: "<node_id> <unique_id in hex>" */
#define DRONECAN_DNA_TABLE_FILE "/sys/dronecan_nodes"

/* Start the dynamic node ID allocation server. Call after dronecan_init(),
 * the table is loaded from DRONECAN_DNA_TABLE_FILE. */
fmt_err_t dronecan_dna_server_init(void);
bool dronecan_dna_server_running(void);

/* node id that is allocated to the unique id, false if none */
bool dronecan_dna_get_entry(uint8_t node_id, uint8_t unique_id[16]);
/* forget all allocations, also in the file */
fmt_err_t dronecan_dna_clear(void);

#ifdef __cplusplus
}
#endif

#endif
