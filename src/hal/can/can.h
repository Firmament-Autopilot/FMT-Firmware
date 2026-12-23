#ifndef CAN_H_
#define CAN_H_

#include <firmament.h>

#include "module/utils/ringbuffer.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CAN_MSG_LEN            sizeof(can_msg)
#define CAN_RX_FIFO_SIZE       64

#define CAN_BAUD_RATE_1000K    1000 /* 1000 kBit/sec */
#define CAN_BAUD_RATE_500K     500  /* 500 kBit/sec */
#define CAN_BAUD_RATE_250K     250  /* 250 kBit/sec */
#define CAN_BAUD_RATE_125K     125  /* 125 kBit/sec */

/* can device command */
#define CAN_OPEN_DEVICE        1000
#define CAN_CLOSE_DEVICE       1001
#define CAN_SET_RX_FILTER      1002
#define CAN_GET_STATUS         1003 /* optional, arg: struct can_status* */

/* serial isr event */
#define CAN_EVENT_RX_IND       0x01 /* Rx indication */
#define CAN_EVENT_TX_DONE      0x02 /* Tx complete   */

#define CAN_RES_TX_OK          0x1000
#define CAN_RES_TX_FAIL        0x1001

/* can_status.state */
#define CAN_STATE_ACTIVE       0
#define CAN_STATE_PASSIVE      1
#define CAN_STATE_BUSOFF       2

#define CAN_ID_STANDARD        ((uint32_t)0x00000000) /*!< Standard Id */
#define CAN_ID_EXTENDED        ((uint32_t)0x00000001) /*!< Extended Id */

#define CAN_FRAME_DATA         ((uint32_t)0x00000000) /*!< Data frame */
#define CAN_FRAME_REMOTE       ((uint32_t)0x00000001) /*!< Remote frame */

#define CAN_FORMAT_CLASSIC_CAN ((uint32_t)0x00000000) /*!< Classic CAN */
#define CAN_FORMAT_FDCAN       ((uint32_t)0x00000001) /*!< FD CAN */

#define CAN_FILTER_TYPE_MASK   ((uint32_t)0x00000001)
#define CAN_FILTER_TYPE_RANGE  ((uint32_t)0x00000002)
#define CAN_FILTER_TYPE_DUAL   ((uint32_t)0x00000003)

/* Default config for serial_configure structure */
#define CAN_DEFAULT_CONFIG                       \
    {                                            \
        CAN_BAUD_RATE_1000K, /* 1000 kBit/sec */ \
    }

typedef struct
{
    uint32_t msg_id;     /*!< Specifies the message identifier (standard/extended).
                             This parameter must be a number between Min_Data = 0 and Max_Data = 0x7FF (0x1FFFFFFF for extended) */
    uint32_t id_type;    /*!< Specifies the type of identifier for the message that will be transmitted. */
    uint32_t frame_type; /*!< Specifies the type of frame for the message that will be transmitted. */
    uint32_t format;     /*!< Specifies the type of format for the message that will be transmitted. */
    uint32_t data_len;   /*!< Specifies the length of the frame that will be transmitted.
                         This parameter must be a number between Min_Data = 0 and Max_Data = 8 (64 for FDCAN) */
    uint8_t data[64];    /*!< Contains the data to be transmitted.
                             This parameter must be a number between Min_Data = 0 and Max_Data = 0xFF */
} can_msg, *can_msg_t;

struct can_configure {
    uint32_t baud_rate;
};

struct can_filter {
    uint32_t id_type;
    uint32_t filter_type;
    uint32_t filter_id1;
    uint32_t filter_id2;
};

struct can_status {
    uint8_t state;        /* CAN_STATE_xxx */
    uint8_t tx_err_cnt;   /* transmit error counter */
    uint8_t rx_err_cnt;   /* receive error counter */
    uint32_t tx_frames;   /* frames sent */
    uint32_t rx_frames;   /* frames received */
    uint32_t rx_overflow; /* frames lost in the receive fifo */
    uint32_t tx_timeout;  /* frames not sent in time and aborted */
};

typedef struct {
    struct rt_device parent;
    const struct can_ops* ops;
    struct can_configure config;
    ringbuffer* rx_fifo;
    volatile uint32_t rx_dropped; /* frames lost because rx_fifo was full */
    rt_sem_t tx_lock;
    struct rt_completion tx_cplt;
    struct rt_completion rx_cplt;
} can_device, *can_dev_t;

/**
 * uart operators
 */
struct can_ops {
    rt_err_t (*configure)(can_dev_t can, struct can_configure* cfg);
    rt_err_t (*control)(can_dev_t can, int cmd, void* arg);
    int (*sendmsg)(can_dev_t can, const can_msg_t msg);
    int (*recvmsg)(can_dev_t can, can_msg_t msg);
};

rt_err_t hal_can_register(can_dev_t can, const char* name, rt_uint32_t flag, void* data);
void hal_can_notify(can_device* can, int event, void* data);

#ifdef __cplusplus
}
#endif

#endif