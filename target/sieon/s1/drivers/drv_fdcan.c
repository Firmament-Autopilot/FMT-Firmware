/******************************************************************************
 * Copyright 2020-2026 The Firmament Authors. All Rights Reserved.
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

#include <firmament.h>

#include "board.h"
#include "drv_fdcan.h"
#include "hal/can/can.h"

/*
 * Two classical CAN buses:
 *
 *   can1  FDCAN1  PH14 RX / PH13 TX  AF9  CAN1 port
 *   can2  FDCAN2  PB5 RX / PB6 TX    AF9  CAN2 port
 *
 * Controller setup:
 * - kernel clock 80 MHz (PLL2Q), 10 time quanta per bit, sample point 80 %.
 * - one standard and one extended filter element with all masks 0, every
 *   data frame goes to Rx FIFO 0 (32 elements).
 * - Tx FIFO of TX_FIFO_NUM elements, so frames leave in the order they are
 *   queued (a multi-frame transfer stays in order). Automatic retransmission
 *   is on; a frame that waits longer than CAN_TX_TIMEOUT_MS (no other node
 *   on the bus, or bus off) is cancelled when a new frame finds the FIFO
 *   full, so old frames do not go out later, e.g. old ESC commands.
 * - the two instances share the 10 KiB message RAM, FDCAN2 starts in the
 *   middle of it.
 */

#define FDCAN_CLOCK_HZ    80000000U
#define FDCAN_TQ_PER_BIT  10U
#define FDCAN2_RAM_OFFSET 1280U /* words */

#define RX_FIFO_NUM       32U
#define TX_FIFO_NUM       16U
#define TX_BUFFER_MASK    ((1U << TX_FIFO_NUM) - 1U)
#define CAN_TX_TIMEOUT_MS 100U

struct stm32_fdcan {
    FDCAN_HandleTypeDef hfdcan;
    FDCAN_GlobalTypeDef* instance;
    uint32_t ram_offset;
    IRQn_Type irq;
    uint32_t tx_start_ms[TX_FIFO_NUM];
    volatile uint32_t tx_pending; /* buffers queued and not reported yet */
    volatile uint32_t tx_frames;
    volatile uint32_t tx_timeout;
    volatile uint32_t rx_frames;
    volatile uint32_t rx_overflow;
    can_device dev;
};

static struct stm32_fdcan fdcan1 = { .instance = FDCAN1, .ram_offset = 0, .irq = FDCAN1_IT0_IRQn };
static struct stm32_fdcan fdcan2 = { .instance = FDCAN2, .ram_offset = FDCAN2_RAM_OFFSET, .irq = FDCAN2_IT0_IRQn };

static struct stm32_fdcan* get_fdcan(FDCAN_HandleTypeDef* hfdcan)
{
    return hfdcan->Instance == FDCAN1 ? &fdcan1 : &fdcan2;
}

void FDCAN1_IT0_IRQHandler(void)
{
    rt_interrupt_enter();
    HAL_FDCAN_IRQHandler(&fdcan1.hfdcan);
    rt_interrupt_leave();
}

void FDCAN2_IT0_IRQHandler(void)
{
    rt_interrupt_enter();
    HAL_FDCAN_IRQHandler(&fdcan2.hfdcan);
    rt_interrupt_leave();
}

/* HAL data length code to bytes, classical CAN only (this HAL version uses
 * the plain DLC value, FDCAN_DLC_BYTES_8 is 8) */
static uint32_t dlc_to_len(uint32_t dlc)
{
    return dlc > 8 ? 8 : dlc;
}

void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef* hfdcan, uint32_t RxFifo0ITs)
{
    struct stm32_fdcan* can = get_fdcan(hfdcan);
    FDCAN_RxHeaderTypeDef header;
    can_msg msg;

    if (RxFifo0ITs & FDCAN_IT_RX_FIFO0_MESSAGE_LOST) {
        can->rx_overflow++;
    }

    while (HAL_FDCAN_GetRxFifoFillLevel(hfdcan, FDCAN_RX_FIFO0) > 0) {
        if (HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &header, msg.data) != HAL_OK) {
            break;
        }
        if (header.RxFrameType != FDCAN_DATA_FRAME || header.FDFormat != FDCAN_CLASSIC_CAN) {
            continue;
        }

        msg.msg_id = header.Identifier;
        msg.id_type = header.IdType == FDCAN_EXTENDED_ID ? CAN_ID_EXTENDED : CAN_ID_STANDARD;
        msg.frame_type = CAN_FRAME_DATA;
        msg.format = CAN_FORMAT_CLASSIC_CAN;
        msg.data_len = dlc_to_len(header.DataLength);

        can->rx_frames++;
        if (can->dev.rx_fifo != RT_NULL) {
            hal_can_notify(&can->dev, CAN_EVENT_RX_IND, &msg);
        }
    }
}

/* The HAL passes the whole TXBTO / TXBCF register. A bit there stays set until
 * its buffer is used again, so only the buffers in tx_pending are new. */
void HAL_FDCAN_TxBufferCompleteCallback(FDCAN_HandleTypeDef* hfdcan, uint32_t BufferIndexes)
{
    struct stm32_fdcan* can = get_fdcan(hfdcan);

    BufferIndexes &= can->tx_pending;
    can->tx_pending &= ~BufferIndexes;
    can->tx_frames += __builtin_popcount(BufferIndexes);
    hal_can_notify(&can->dev, CAN_EVENT_TX_DONE, RT_NULL);
}

void HAL_FDCAN_TxBufferAbortCallback(FDCAN_HandleTypeDef* hfdcan, uint32_t BufferIndexes)
{
    struct stm32_fdcan* can = get_fdcan(hfdcan);

    /* a frame that was sent before the abort has its TXBTO bit set too, it is
     * counted in the complete callback */
    BufferIndexes &= can->tx_pending & ~hfdcan->Instance->TXBTO;
    can->tx_pending &= ~BufferIndexes;
    can->tx_timeout += __builtin_popcount(BufferIndexes);
    hal_can_notify(&can->dev, CAN_EVENT_TX_DONE, RT_NULL);
}

void HAL_FDCAN_ErrorStatusCallback(FDCAN_HandleTypeDef* hfdcan, uint32_t ErrorStatusITs)
{
    if (ErrorStatusITs & FDCAN_IT_BUS_OFF) {
        /* the controller stops with INIT set at bus off; clearing INIT
         * starts the recovery (128 x 11 recessive bits) */
        CLEAR_BIT(hfdcan->Instance->CCCR, FDCAN_CCCR_INIT);
    }
}

static rt_err_t fdcan_hw_init(struct stm32_fdcan* can, uint32_t baud_kbps)
{
    FDCAN_HandleTypeDef* h = &can->hfdcan;
    FDCAN_FilterTypeDef filter = { 0 };
    uint32_t prescaler;

    if (baud_kbps == 0 || FDCAN_CLOCK_HZ % (baud_kbps * 1000U * FDCAN_TQ_PER_BIT) != 0) {
        return RT_EINVAL;
    }
    prescaler = FDCAN_CLOCK_HZ / (baud_kbps * 1000U * FDCAN_TQ_PER_BIT);

    if (h->State != HAL_FDCAN_STATE_RESET) {
        HAL_FDCAN_Stop(h);
        HAL_FDCAN_DeInit(h);
    }

    h->Instance = can->instance;
    h->Init.FrameFormat = FDCAN_FRAME_CLASSIC;
    h->Init.Mode = FDCAN_MODE_NORMAL;
    h->Init.AutoRetransmission = ENABLE;
    h->Init.TransmitPause = DISABLE;
    h->Init.ProtocolException = DISABLE;
    /* sync 1 + seg1 7 + seg2 2 = 10 quanta, sample point 80 % */
    h->Init.NominalPrescaler = prescaler;
    h->Init.NominalSyncJumpWidth = 2;
    h->Init.NominalTimeSeg1 = 7;
    h->Init.NominalTimeSeg2 = 2;
    /* data phase is not used (classical CAN), any valid value */
    h->Init.DataPrescaler = 1;
    h->Init.DataSyncJumpWidth = 1;
    h->Init.DataTimeSeg1 = 1;
    h->Init.DataTimeSeg2 = 1;
    h->Init.MessageRAMOffset = can->ram_offset;
    h->Init.StdFiltersNbr = 1;
    h->Init.ExtFiltersNbr = 1;
    h->Init.RxFifo0ElmtsNbr = RX_FIFO_NUM;
    h->Init.RxFifo0ElmtSize = FDCAN_DATA_BYTES_8;
    h->Init.RxFifo1ElmtsNbr = 0;
    h->Init.RxFifo1ElmtSize = FDCAN_DATA_BYTES_8;
    h->Init.RxBuffersNbr = 0;
    h->Init.RxBufferSize = FDCAN_DATA_BYTES_8;
    h->Init.TxEventsNbr = 0;
    h->Init.TxBuffersNbr = 0;
    h->Init.TxFifoQueueElmtsNbr = TX_FIFO_NUM;
    h->Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
    h->Init.TxElmtSize = FDCAN_DATA_BYTES_8;
    if (HAL_FDCAN_Init(h) != HAL_OK) {
        return RT_ERROR;
    }

    /* accept every standard and extended data frame */
    filter.FilterIndex = 0;
    filter.FilterType = FDCAN_FILTER_MASK;
    filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
    filter.FilterID1 = 0;
    filter.FilterID2 = 0;
    filter.IdType = FDCAN_STANDARD_ID;
    if (HAL_FDCAN_ConfigFilter(h, &filter) != HAL_OK) {
        return RT_ERROR;
    }
    filter.IdType = FDCAN_EXTENDED_ID;
    if (HAL_FDCAN_ConfigFilter(h, &filter) != HAL_OK) {
        return RT_ERROR;
    }
    if (HAL_FDCAN_ConfigGlobalFilter(h, FDCAN_ACCEPT_IN_RX_FIFO0, FDCAN_ACCEPT_IN_RX_FIFO0, FDCAN_REJECT_REMOTE, FDCAN_REJECT_REMOTE) != HAL_OK) {
        return RT_ERROR;
    }
    /* overwrite the oldest frame when the Rx FIFO is full */
    if (HAL_FDCAN_ConfigRxFifoOverwrite(h, FDCAN_RX_FIFO0, FDCAN_RX_FIFO_OVERWRITE) != HAL_OK) {
        return RT_ERROR;
    }

    if (HAL_FDCAN_ActivateNotification(h, FDCAN_IT_RX_FIFO0_NEW_MESSAGE | FDCAN_IT_RX_FIFO0_MESSAGE_LOST | FDCAN_IT_BUS_OFF, 0) != HAL_OK) {
        return RT_ERROR;
    }
    if (HAL_FDCAN_ActivateNotification(h, FDCAN_IT_TX_COMPLETE | FDCAN_IT_TX_ABORT_COMPLETE, TX_BUFFER_MASK) != HAL_OK) {
        return RT_ERROR;
    }

    can->tx_pending = 0;
    if (HAL_FDCAN_Start(h) != HAL_OK) {
        return RT_ERROR;
    }

    return RT_EOK;
}

static rt_err_t can_configure(can_dev_t can, struct can_configure* cfg)
{
    return fdcan_hw_init((struct stm32_fdcan*)can->parent.user_data, cfg->baud_rate);
}

static rt_err_t can_control(can_dev_t can, int cmd, void* arg)
{
    struct stm32_fdcan* fdcan = (struct stm32_fdcan*)can->parent.user_data;

    switch (cmd) {
    case CAN_OPEN_DEVICE:
        HAL_NVIC_SetPriority(fdcan->irq, 1, 0);
        HAL_NVIC_EnableIRQ(fdcan->irq);
        break;
    case CAN_CLOSE_DEVICE:
        HAL_NVIC_DisableIRQ(fdcan->irq);
        break;
    case CAN_SET_RX_FILTER:
        /* not supported yet, all frames are accepted */
        break;
    case CAN_GET_STATUS: {
        struct can_status* status = (struct can_status*)arg;
        FDCAN_ProtocolStatusTypeDef ps;
        FDCAN_ErrorCountersTypeDef ec;

        if (status == NULL) {
            return RT_EINVAL;
        }
        HAL_FDCAN_GetProtocolStatus(&fdcan->hfdcan, &ps);
        HAL_FDCAN_GetErrorCounters(&fdcan->hfdcan, &ec);
        status->state = ps.BusOff ? CAN_STATE_BUSOFF : (ps.ErrorPassive ? CAN_STATE_PASSIVE : CAN_STATE_ACTIVE);
        status->tx_err_cnt = (uint8_t)ec.TxErrorCnt;
        status->rx_err_cnt = (uint8_t)ec.RxErrorCnt;
        status->tx_frames = fdcan->tx_frames;
        status->rx_frames = fdcan->rx_frames;
        status->rx_overflow = fdcan->rx_overflow;
        status->tx_timeout = fdcan->tx_timeout;
    } break;
    default:
        return RT_EINVAL;
    }

    return RT_EOK;
}

/* cancel the frames that wait too long, the FIFO has room again after the
 * abort complete interrupt */
static void abort_stale_frames(struct stm32_fdcan* fdcan)
{
    uint32_t pending = fdcan->hfdcan.Instance->TXBRP & TX_BUFFER_MASK;
    uint32_t now = systime_now_ms();
    uint32_t stale = 0;

    for (uint32_t i = 0; i < TX_FIFO_NUM; i++) {
        if ((pending & (1U << i)) && now - fdcan->tx_start_ms[i] > CAN_TX_TIMEOUT_MS) {
            stale |= 1U << i;
        }
    }
    if (stale) {
        HAL_FDCAN_AbortTxRequest(&fdcan->hfdcan, stale);
    }
}

/* return 1 if the frame is queued in the Tx FIFO, 0 if it has to wait */
static int send_canmsg(can_dev_t can, const can_msg_t msg)
{
    struct stm32_fdcan* fdcan = (struct stm32_fdcan*)can->parent.user_data;
    FDCAN_TxHeaderTypeDef header;
    uint32_t index;
    rt_base_t level;

    if (msg->format != CAN_FORMAT_CLASSIC_CAN || msg->data_len > 8) {
        return 0;
    }

    if (HAL_FDCAN_GetTxFifoFreeLevel(&fdcan->hfdcan) == 0) {
        abort_stale_frames(fdcan);
        return 0;
    }

    header.Identifier = msg->msg_id;
    header.IdType = (msg->id_type == CAN_ID_EXTENDED) ? FDCAN_EXTENDED_ID : FDCAN_STANDARD_ID;
    header.TxFrameType = (msg->frame_type == CAN_FRAME_REMOTE) ? FDCAN_REMOTE_FRAME : FDCAN_DATA_FRAME;
    header.DataLength = msg->data_len; /* FDCAN_DLC_BYTES_0..8 */
    header.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
    header.BitRateSwitch = FDCAN_BRS_OFF;
    header.FDFormat = FDCAN_CLASSIC_CAN;
    header.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
    header.MessageMarker = 0;

    /* the complete interrupt must not come before tx_pending is set */
    level = rt_hw_interrupt_disable();
    if (HAL_FDCAN_AddMessageToTxFifoQ(&fdcan->hfdcan, &header, msg->data) != HAL_OK) {
        rt_hw_interrupt_enable(level);
        return 0;
    }
    index = HAL_FDCAN_GetLatestTxFifoQRequestBuffer(&fdcan->hfdcan);
    if (index != 0) {
        fdcan->tx_start_ms[__builtin_ctz(index)] = systime_now_ms();
        fdcan->tx_pending |= index;
    }
    rt_hw_interrupt_enable(level);

    return 1;
}

static int recv_canmsg(can_dev_t can, can_msg_t msg)
{
    /* frames are received in the interrupt (RT_DEVICE_FLAG_INT_RX) */
    return 0;
}

static const struct can_ops can_dev_ops = {
    .configure = can_configure,
    .control = can_control,
    .sendmsg = send_canmsg,
    .recvmsg = recv_canmsg
};

void HAL_FDCAN_MspInit(FDCAN_HandleTypeDef* hfdcan)
{
    GPIO_InitTypeDef GPIO_InitStruct = { 0 };

    /* one kernel clock for both instances, never switched off */
    LL_RCC_SetFDCANClockSource(LL_RCC_FDCAN_CLKSOURCE_PLL2Q);
    __HAL_RCC_FDCAN_CLK_ENABLE();

    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN1;

    if (hfdcan->Instance == FDCAN1) {
        __HAL_RCC_GPIOH_CLK_ENABLE();
        GPIO_InitStruct.Pin = GPIO_PIN_13 | GPIO_PIN_14;
        HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);
    } else if (hfdcan->Instance == FDCAN2) {
        __HAL_RCC_GPIOB_CLK_ENABLE();
        GPIO_InitStruct.Pin = GPIO_PIN_5 | GPIO_PIN_6;
        GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN2;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
}

rt_err_t drv_fdcan_init(void)
{
    struct can_configure config = CAN_DEFAULT_CONFIG;

    fdcan1.dev.ops = &can_dev_ops;
    fdcan1.dev.config = config;
    fdcan2.dev.ops = &can_dev_ops;
    fdcan2.dev.config = config;

    RT_TRY(hal_can_register(&fdcan1.dev, "can1", RT_DEVICE_FLAG_RDWR | RT_DEVICE_FLAG_INT_RX, &fdcan1));
    RT_TRY(hal_can_register(&fdcan2.dev, "can2", RT_DEVICE_FLAG_RDWR | RT_DEVICE_FLAG_INT_RX, &fdcan2));

    return RT_EOK;
}
