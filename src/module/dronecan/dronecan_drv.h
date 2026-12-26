#ifndef DRONECAN_DRV_H__
#define DRONECAN_DRV_H__

#include "canard.h"
#include "dronecan.h"
#include "hal/can/can.h"
#include <firmament.h>

/* Convert between the libcanard frame and the can hal message. The can
 * device must be opened with RT_DEVICE_FLAG_INT_RX. Both return the number
 * of frames transferred (0 or 1). */

rt_inline int16_t dronecanTransmit(rt_device_t dronecan_dev, const CanardCANFrame* frame)
{
    can_msg msg;

    msg.msg_id = frame->id & CANARD_CAN_EXT_ID_MASK;
    msg.id_type = (frame->id & CANARD_CAN_FRAME_EFF) ? CAN_ID_EXTENDED : CAN_ID_STANDARD;
    msg.frame_type = (frame->id & CANARD_CAN_FRAME_RTR) ? CAN_FRAME_REMOTE : CAN_FRAME_DATA;
    msg.format = CAN_FORMAT_CLASSIC_CAN;
    msg.data_len = frame->data_len;
    memcpy(msg.data, frame->data, frame->data_len);

    /* do not wait for the transmission, the frame stays queued in the driver */
    return rt_device_write(dronecan_dev, RT_WAITING_NO, &msg, 1);
}

rt_inline int16_t dronecanReceive(rt_device_t dronecan_dev, CanardCANFrame* out_frame)
{
    can_msg msg;

    if (rt_device_read(dronecan_dev, RT_WAITING_NO, &msg, 1) != 1) {
        return 0;
    }

    memset(out_frame, 0, sizeof(CanardCANFrame));
    out_frame->id = msg.msg_id;
    if (msg.id_type == CAN_ID_EXTENDED) {
        out_frame->id |= CANARD_CAN_FRAME_EFF;
    }
    if (msg.frame_type == CAN_FRAME_REMOTE) {
        out_frame->id |= CANARD_CAN_FRAME_RTR;
    }
    out_frame->data_len = msg.data_len > CANARD_CAN_FRAME_MAX_DATA_LEN ? CANARD_CAN_FRAME_MAX_DATA_LEN : msg.data_len;
    memcpy(out_frame->data, msg.data, out_frame->data_len);

    return 1;
}

#endif
