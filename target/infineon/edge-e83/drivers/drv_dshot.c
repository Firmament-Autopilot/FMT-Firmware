/****************************************************************************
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
#include "drv_dshot.h"

#include <stddef.h>

#include "cy_dma.h"
#include "cy_sysclk.h"
#include "cy_sysint.h"
#include "cy_tcpwm_pwm.h"
#include "cy_trigmux.h"
#include "cycfg_peripheral_clocks.h"
#include "cycfg_peripherals.h"
#include "module/system/systime.h"

#define DSHOT_FRAME_BITS       (16U)
#define DSHOT_DMA_WORDS        (17U)
/* Keep the same conservative frame spacing at both supported bit rates. */
#define DSHOT_MIN_FRAME_US     (110U)
#define DSHOT_QUEUE_TIMEOUT_US (2000U)

/* PERI0 group 1 has no spare dividers. Reuse the generated /1 clock without
 * changing it; the other PWM outputs keep their original 16.5-bit divider. */
#define DSHOT_CLOCK_TYPE       CY_SYSCLK_DIV_8_BIT
#define DSHOT_CLOCK_DIVIDER    CYBSP_USB_OS_TIMER_CLK_DIV_NUM

struct dshot_channel {
    uint32_t counter;
    en_clk_dst_t clock;
    uint32_t trigger_in;
    const cy_stc_tcpwm_pwm_config_t* pwm_config;
};

/* Both cores share DW1. Eight concurrent transfers can miss a DShot600
 * compare swap and repeat a bit. Limit each core to two active transfers. */
#define DSHOT_LANES 2U
#define DSHOT_IDLE  E83_DSHOT_CHANNELS
#define DSHOT_CHANNEL(counter, group, index)                                                                                                        \
    {                                                                                                                                               \
        counter, PCLK_TCPWM0_CLOCK_COUNTER_EN##counter, PERI_0_TRIG_IN_MUX_0_TCPWM0_TR_OUT0##counter, &tcpwm_0_group_##group##_cnt_##index##_config \
    }

#if defined(COMPONENT_CM33) || defined(CORE_NAME_CM33_0)
    #define DSHOT_DMA_FIRST 4U
static const struct dshot_channel channels[E83_DSHOT_CHANNELS] = {
    DSHOT_CHANNEL(258, 1, 2),
    DSHOT_CHANNEL(259, 1, 3),
    DSHOT_CHANNEL(260, 1, 4),
    DSHOT_CHANNEL(5, 0, 5),
    DSHOT_CHANNEL(278, 1, 22),
    DSHOT_CHANNEL(279, 1, 23),
    DSHOT_CHANNEL(4, 0, 4),
    DSHOT_CHANNEL(261, 1, 5),
};
static const IRQn_Type dma_irqs[DSHOT_LANES] = {
    m33syscpuss_interrupts_dw1_4_IRQn,
    m33syscpuss_interrupts_dw1_5_IRQn,
};
#elif defined(COMPONENT_CM55) || defined(CORE_NAME_CM55_0)
    #define DSHOT_DMA_FIRST 0U
static const struct dshot_channel channels[E83_DSHOT_CHANNELS] = {
    DSHOT_CHANNEL(271, 1, 15),
    DSHOT_CHANNEL(264, 1, 8),
    DSHOT_CHANNEL(265, 1, 9),
    DSHOT_CHANNEL(266, 1, 10),
    DSHOT_CHANNEL(267, 1, 11),
    DSHOT_CHANNEL(269, 1, 13),
    DSHOT_CHANNEL(273, 1, 17),
    DSHOT_CHANNEL(275, 1, 19),
};
static const IRQn_Type dma_irqs[DSHOT_LANES] = {
    m33syscpuss_interrupts_dw1_0_IRQn,
    m33syscpuss_interrupts_dw1_1_IRQn,
};
#else
    #error Select the E83 output owner (CM33 or CM55)
#endif

/* Each descriptor and each channel occupies whole 32-byte cache lines. The
 * SoCMEM section keeps DMA data out of DTCM and the small IPC shared region.
 * Configure resets the buffers before DMA setup. */
struct dshot_dma_data {
    cy_stc_dma_descriptor_t frame;
    uint32_t reserved0[2];
    cy_stc_dma_descriptor_t stop;
    uint32_t reserved1[2];
    uint32_t compare[24];
    uint32_t stop_control[8];
};

_Static_assert(sizeof(cy_stc_dma_descriptor_t) == 24U, "DMA descriptor padding must match the PDL");
_Static_assert(sizeof(struct dshot_dma_data) % 32U == 0U, "DMA channels must use whole cache lines");
_Static_assert(offsetof(struct dshot_dma_data, frame) % 32U == 0U, "Frame descriptor must be cache aligned");
_Static_assert(offsetof(struct dshot_dma_data, stop) % 32U == 0U, "Stop descriptor must be cache aligned");
_Static_assert(offsetof(struct dshot_dma_data, compare) % 32U == 0U, "Waveform buffer must be cache aligned");
_Static_assert(offsetof(struct dshot_dma_data, stop_control) % 32U == 0U, "Stop data must be cache aligned");

#if defined(COMPONENT_CM55) || defined(CORE_NAME_CM55_0)
CY_SECTION(".cy_socmem_bss")
#endif
CY_ALIGN(32)
static struct dshot_dma_data dma_data[E83_DSHOT_CHANNELS];

static uint16_t last_value[E83_DSHOT_CHANNELS];
static uint64_t last_start_us[E83_DSHOT_CHANNELS];
static uint64_t stopped_us;
static uint16_t configured_mask;
static uint16_t sent_mask;
static uint32_t period_ticks;
static uint32_t zero_ticks;
static uint32_t one_ticks;
static rt_bool_t configured;
static rt_bool_t stopped_after_frame;
static volatile rt_bool_t enabled;
static volatile uint8_t active_channel[DSHOT_LANES];
/* One FIFO per lane, linked by channel number. Each waveform can occur once. */
static volatile uint8_t next_channel[E83_DSHOT_CHANNELS];
static uint64_t queued_us[E83_DSHOT_CHANNELS];
static void dshot_start_channel(uint32_t channel);
static void dshot_clean_cache(void* address, uint32_t size)
{
#if defined(__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)
    SCB_CleanDCache_by_Addr(address, (int32_t)size);
#else
    (void)address;
    (void)size;
#endif
    __DSB();
}

/* Interrupts are held by callers. Do not touch DMA source memory here: a bus
 * transaction already in flight may finish after the channel is disabled. */
static void dshot_stop_all(void)
{
    enabled = RT_FALSE;
    if (sent_mask != 0U) {
        stopped_us = systime_now_us();
        stopped_after_frame = RT_TRUE;
    }
    for (uint32_t lane = 0; lane < DSHOT_LANES; lane++) {
        Cy_DMA_Channel_Disable(DW1, DSHOT_DMA_FIRST + lane);
        Cy_DMA_Channel_ClearInterrupt(DW1, DSHOT_DMA_FIRST + lane);
        NVIC_ClearPendingIRQ(dma_irqs[lane]);
        active_channel[lane] = DSHOT_IDLE;
    }
    for (uint32_t i = 0; i < E83_DSHOT_CHANNELS; i++) {
        uint32_t counter = channels[i].counter;
        uint32_t group = TCPWM_GRP_CNT_GET_GRP(counter);
        uint32_t control;

        Cy_TCPWM_TriggerStopOrKill_Single(TCPWM0, counter);
        /* Also cover a configure failure before PWM_Init reached this channel. */
        control = TCPWM_GRP_CNT_CTRL(TCPWM0, group, counter);
        control &= ~(TCPWM_GRP_CNT_V2_CTRL_ENABLED_Msk | TCPWM_GRP_CNT_V2_CTRL_PWM_DISABLE_MODE_Msk);
        control |= _VAL2FLD(TCPWM_GRP_CNT_V2_CTRL_PWM_DISABLE_MODE, CY_TCPWM_PWM_OUTPUT_LOW);
        TCPWM_GRP_CNT_CTRL(TCPWM0, group, counter) = control;
        last_value[i] = 1000U;
    }
    __DSB();
}

static void dshot_dma_isr(uint32_t lane)
{
    uint32_t dma = DSHOT_DMA_FIRST + lane;

    rt_interrupt_enter();
    cy_en_dma_intr_cause_t status = Cy_DMA_Channel_GetStatus(DW1, dma);
    Cy_DMA_Channel_ClearInterrupt(DW1, dma);
    uint8_t previous = active_channel[lane];
    if (enabled && status == CY_DMA_INTR_CAUSE_COMPLETION && previous != DSHOT_IDLE) {
        uint8_t next = next_channel[previous];
        active_channel[lane] = DSHOT_IDLE;
        if (next != DSHOT_IDLE) {
            if (systime_now_us() - queued_us[next] >= DSHOT_QUEUE_TIMEOUT_US) {
                dshot_stop_all();
            } else {
                dshot_start_channel(next);
            }
        }
    } else if (enabled) {
        /* Bus/descriptor errors stop the outputs even if no further actuator
         * write occurs. Recovery requires an explicit enable or reboot. */
        dshot_stop_all();
    }
    __DSB();
    rt_interrupt_leave();
}

static void dshot_dma0_isr(void) { dshot_dma_isr(0U); }
static void dshot_dma1_isr(void) { dshot_dma_isr(1U); }

static const cy_israddress dma_handlers[DSHOT_LANES] = {
    dshot_dma0_isr,
    dshot_dma1_isr,
};

static rt_bool_t dshot_dma_active(uint32_t lane)
{
    uint32_t channel = DSHOT_DMA_FIRST + lane;
    return Cy_DMA_Channel_IsEnabled(DW1, channel)
        || ((Cy_DMA_GetActiveChannel(DW1) & (1UL << channel)) != 0U)
        || (Cy_DMA_GetActiveChannelIndex(DW1) == channel);
}

static rt_bool_t dshot_valid_selection(uint16_t mask, rt_size_t size)
{
    rt_size_t count = 0U;

    if (mask == 0U || (mask & ~configured_mask) != 0U) {
        return RT_FALSE;
    }
    for (uint32_t i = 0; i < E83_DSHOT_CHANNELS; i++) {
        count += (mask >> i) & 1U;
    }
    /* Actuator HAL sizes count uint16_t channel values, not bytes. */
    return size == count;
}

/* 1000 is an explicit motor stop. Ordinary actuator writes never send ESC
 * commands 1..47; 1001 and 2000 map to the endpoints of the throttle range. */
static uint16_t dshot_encode_value(uint16_t value)
{
    if (value <= 1000U) {
        return DSHOT_CMD_MOTOR_STOP;
    }
    if (value >= 2000U) {
        return DSHOT_MAX_THROTTLE;
    }
    return (uint16_t)(DSHOT_MIN_THROTTLE
                      + ((uint32_t)(value - 1001U) * DSHOT_RANGE) / 999U);
}

static rt_err_t dshot_init_dma(uint32_t channel)
{
    const uint32_t counter = channels[channel].counter;
    const uint32_t group = TCPWM_GRP_CNT_GET_GRP(counter);
    struct dshot_dma_data* data = &dma_data[channel];
    cy_stc_dma_descriptor_config_t descriptor = {
        .retrigger = CY_DMA_RETRIG_IM,
        .interruptType = CY_DMA_DESCR_CHAIN,
        .triggerOutType = CY_DMA_DESCR,
        .channelState = CY_DMA_CHANNEL_ENABLED,
        .triggerInType = CY_DMA_1ELEMENT,
        .dataSize = CY_DMA_WORD,
        .srcTransferSize = CY_DMA_TRANSFER_SIZE_WORD,
        .dstTransferSize = CY_DMA_TRANSFER_SIZE_WORD,
        .descriptorType = CY_DMA_1D_TRANSFER,
        .srcAddress = &data->compare[1],
        .dstAddress = (void*)&TCPWM_GRP_CNT_CC0_BUFF(TCPWM0, group, counter),
        .srcXincrement = 1,
        .dstXincrement = 0,
        .xCount = DSHOT_DMA_WORDS,
        .srcYincrement = 0,
        .dstYincrement = 0,
        .yCount = 1,
        .nextDescriptor = &data->stop,
    };
    cy_stc_dma_channel_config_t channel_config = {
        .descriptor = &data->frame,
        .preemptable = false,
        .priority = 0,
        .enable = false,
        .bufferable = false,
    };

    if (Cy_DMA_Descriptor_Init(&data->frame, &descriptor) != CY_DMA_SUCCESS) {
        return RT_ERROR;
    }

    /* At the TC following both zero entries, stop the PWM in hardware. The
     * output does not depend on ISR latency or a repeated frame to stay low. */
    data->stop_control[0] = TCPWM_GRP_CNT_CTRL(TCPWM0, group, counter)
        & ~TCPWM_GRP_CNT_V2_CTRL_ENABLED_Msk;
    descriptor.channelState = CY_DMA_CHANNEL_DISABLED;
    descriptor.descriptorType = CY_DMA_SINGLE_TRANSFER;
    descriptor.srcAddress = &data->stop_control[0];
    descriptor.dstAddress = (void*)&TCPWM_GRP_CNT_CTRL(TCPWM0, group, counter);
    descriptor.srcXincrement = 0;
    descriptor.xCount = 1;
    descriptor.nextDescriptor = NULL;
    if (Cy_DMA_Descriptor_Init(&data->stop, &descriptor) != CY_DMA_SUCCESS
        || (channel < DSHOT_LANES && Cy_DMA_Channel_Init(DW1, DSHOT_DMA_FIRST + channel, &channel_config) != CY_DMA_SUCCESS)) {
        return RT_ERROR;
    }
    dshot_clean_cache(data, sizeof(*data));

    return RT_EOK;
}

rt_err_t drv_dshot_configure(const struct actuator_configure* cfg)
{
    rt_base_t level;
    uint32_t clock_hz;
    uint32_t bit_rate;
    rt_err_t result = RT_ERROR;

    if (cfg == NULL || cfg->protocol != ACT_PROTOCOL_DSHOT
        || cfg->chan_num == 0U || cfg->chan_num > E83_DSHOT_CHANNELS
        || (cfg->dshot_config.speed != 300U && cfg->dshot_config.speed != 600U)
        || cfg->dshot_config.telem_req) {
        return RT_EINVAL;
    }
    bit_rate = cfg->dshot_config.speed * 1000U;

    level = rt_hw_interrupt_disable();
    if (enabled) {
        rt_hw_interrupt_enable(level);
        return RT_EBUSY;
    }
    for (uint32_t i = 0; i < DSHOT_LANES; i++) {
        if (dshot_dma_active(i)) {
            rt_hw_interrupt_enable(level);
            return RT_EBUSY;
        }
    }

    configured = RT_FALSE;
    configured_mask = 0U;
    sent_mask = 0U;
    for (uint32_t i = 0; i < DSHOT_LANES; i++) {
        NVIC_DisableIRQ(dma_irqs[i]);
        NVIC_ClearPendingIRQ(dma_irqs[i]);
        Cy_DMA_Channel_SetInterruptMask(DW1, DSHOT_DMA_FIRST + i, 0U);
    }
    rt_memset(dma_data, 0, sizeof(dma_data));

    clock_hz = Cy_SysClk_PeriPclkGetFrequency(channels[0].clock,
                                              DSHOT_CLOCK_TYPE,
                                              DSHOT_CLOCK_DIVIDER);
    period_ticks = (clock_hz + bit_rate / 2U) / bit_rate;
    if (!Cy_SysClk_PeriPclkGetDividerEnabled(channels[0].clock,
                                             DSHOT_CLOCK_TYPE,
                                             DSHOT_CLOCK_DIVIDER)
        || period_ticks < 16U || period_ticks > 65536U) {
        goto out;
    }
    /* Reject a changed clock tree that cannot approximate the selected rate to 1%. */
    if ((uint64_t)clock_hz < (uint64_t)period_ticks * (bit_rate - bit_rate / 100U)
        || (uint64_t)clock_hz > (uint64_t)period_ticks * (bit_rate + bit_rate / 100U)) {
        goto out;
    }
    zero_ticks = (period_ticks * 3U + 4U) / 8U;
    one_ticks = (period_ticks * 3U + 2U) / 4U;

    for (uint32_t i = 0; i < E83_DSHOT_CHANNELS; i++) {
        cy_stc_tcpwm_pwm_config_t pwm = *channels[i].pwm_config;
        uint32_t counter = channels[i].counter;

        Cy_TCPWM_TriggerStopOrKill_Single(TCPWM0, counter);
        Cy_TCPWM_PWM_Disable(TCPWM0, counter);
        pwm.clockPrescaler = CY_TCPWM_PWM_PRESCALER_DIVBY_1;
        pwm.runMode = CY_TCPWM_PWM_CONTINUOUS;
        pwm.period0 = period_ticks - 1U;
        pwm.period1 = period_ticks - 1U;
        pwm.compare0 = 0U;
        pwm.compare1 = 0U;
        pwm.enableCompareSwap = true;
        pwm.swapInput = CY_TCPWM_INPUT_1;
        pwm.swapInputMode = CY_TCPWM_INPUT_LEVEL;
        pwm.interruptSources = 0U;
        /* M7/M8 use LINE_COMPL. Keep the board's inverted source and output
         * polarity so both the data pulses and the disabled level match LINE. */
        pwm.pwmOnDisable = CY_TCPWM_PWM_OUTPUT_LOW;
        pwm.trigger0Event = CY_TCPWM_CNT_TRIGGER_ON_TC;
        pwm.trigger1Event = CY_TCPWM_CNT_TRIGGER_ON_DISABLED;

        if (Cy_TCPWM_PWM_Init(TCPWM0, counter, &pwm) != CY_TCPWM_SUCCESS
            || Cy_SysClk_PeriPclkAssignDivider(channels[i].clock,
                                               DSHOT_CLOCK_TYPE,
                                               DSHOT_CLOCK_DIVIDER)
                != CY_SYSCLK_SUCCESS
            || dshot_init_dma(i) != RT_EOK) {
            goto out;
        }
        last_value[i] = 1000U;
    }
    for (uint32_t i = 0; i < DSHOT_LANES; i++) {
        cy_stc_sysint_t irq_config = {
            .intrSrc = dma_irqs[i],
            .intrPriority = 6U,
        };
        if (Cy_SysInt_Init(&irq_config, dma_handlers[i]) != CY_SYSINT_SUCCESS) {
            goto out;
        }
    }
    Cy_DMA_Enable(DW1);
    configured_mask = (uint16_t)((1UL << cfg->chan_num) - 1UL);
    configured = RT_TRUE;
    result = RT_EOK;

out:
    dshot_stop_all();
    if (result == RT_EOK) {
        for (uint32_t i = 0; i < DSHOT_LANES; i++) {
            Cy_DMA_Channel_SetInterruptMask(DW1, DSHOT_DMA_FIRST + i, CY_DMA_INTR_MASK);
            NVIC_EnableIRQ(dma_irqs[i]);
        }
    }
    rt_hw_interrupt_enable(level);
    return result;
}

/* Caller has checked all selected channels before any source buffer changes.
 * TC0 sends bit15 from the preloaded compare. At each TC the buffer is swapped
 * first, then DMA loads the next compare for the following TC. The last two
 * words are zero so neither compare register can replay the final data bit. */
static void dshot_queue_channel(uint32_t channel, uint16_t value)
{
    struct dshot_dma_data* data = &dma_data[channel];
    uint16_t frame = dshot_pack_frame(dshot_encode_value(value), false);

    for (uint32_t bit = 0; bit < DSHOT_FRAME_BITS; bit++) {
        data->compare[bit] = (frame & (0x8000U >> bit)) ? one_ticks : zero_ticks;
    }
    data->compare[16] = 0U;
    data->compare[17] = 0U;
    dshot_clean_cache(data->compare, sizeof(data->compare));
    last_value[channel] = value;
    uint8_t tail = active_channel[channel % DSHOT_LANES];
    next_channel[channel] = DSHOT_IDLE;
    if (tail == DSHOT_IDLE) {
        dshot_start_channel(channel);
    } else {
        while (next_channel[tail] != DSHOT_IDLE) {
            tail = next_channel[tail];
        }
        queued_us[channel] = systime_now_us();
        next_channel[tail] = channel;
    }
}

static void dshot_start_channel(uint32_t channel)
{
    struct dshot_dma_data* data = &dma_data[channel];
    uint32_t counter = channels[channel].counter;
    uint32_t lane = channel % DSHOT_LANES;
    uint32_t dma = DSHOT_DMA_FIRST + lane;
    if (Cy_TrigMux_Connect(channels[channel].trigger_in, PERI_0_TRIG_OUT_MUX_0_PDMA1_TR_IN0 + dma, false, TRIGGER_TYPE_EDGE) != CY_TRIGMUX_SUCCESS) {
        dshot_stop_all();
        return;
    }
    active_channel[lane] = channel;
    Cy_TCPWM_TriggerStopOrKill_Single(TCPWM0, counter);
    Cy_TCPWM_PWM_Disable(TCPWM0, counter);
    Cy_TCPWM_PWM_SetCompare0Val(TCPWM0, counter, data->compare[0]);
    Cy_TCPWM_PWM_SetCompare0BufVal(TCPWM0, counter, data->compare[0]);
    Cy_TCPWM_PWM_SetCounter(TCPWM0, counter, period_ticks - 1U);
    Cy_DMA_Channel_SetDescriptor(DW1, dma, &data->frame);
    Cy_DMA_Channel_Enable(DW1, dma);
    Cy_TCPWM_PWM_Enable(TCPWM0, counter);
    Cy_TCPWM_TriggerStart_Single(TCPWM0, counter);
    last_start_us[channel] = systime_now_us();
    sent_mask |= (uint16_t)(1U << channel);
}

rt_err_t drv_dshot_enable(void)
{
    rt_base_t level = rt_hw_interrupt_disable();
    uint64_t now = systime_now_us();

    if (!configured) {
        rt_hw_interrupt_enable(level);
        return RT_ERROR;
    }
    if (enabled) {
        rt_hw_interrupt_enable(level);
        return RT_EOK;
    }
    if (stopped_after_frame && now - stopped_us < DSHOT_MIN_FRAME_US) {
        rt_hw_interrupt_enable(level);
        return RT_EBUSY;
    }
    for (uint32_t i = 0; i < E83_DSHOT_CHANNELS; i++) {
        if (dshot_dma_active(i % DSHOT_LANES)
            || ((sent_mask & (1U << i)) && now - last_start_us[i] < DSHOT_MIN_FRAME_US)) {
            rt_hw_interrupt_enable(level);
            return RT_EBUSY;
        }
    }
    enabled = RT_TRUE;
    for (uint32_t i = 0; i < E83_DSHOT_CHANNELS; i++) {
        if (configured_mask & (1U << i)) {
            dshot_queue_channel(i, 1000U);
            if (!enabled) {
                rt_hw_interrupt_enable(level);
                return RT_ERROR;
            }
        }
    }
    rt_hw_interrupt_enable(level);
    return RT_EOK;
}

rt_err_t drv_dshot_disable(void)
{
    rt_base_t level = rt_hw_interrupt_disable();

    if (configured) {
        dshot_stop_all();
    }
    rt_hw_interrupt_enable(level);
    return RT_EOK;
}

rt_size_t drv_dshot_write(rt_uint16_t chan_sel, const rt_uint16_t* chan_val, rt_size_t size)
{
    rt_base_t level = rt_hw_interrupt_disable();
    uint64_t now = systime_now_us();
    uint32_t index = 0U;

    if (!configured || !enabled || chan_val == NULL || !dshot_valid_selection(chan_sel, size)) {
        goto rejected;
    }
    /* All-or-nothing: a busy channel must not partially update another motor,
     * nor overwrite a waveform/descriptor still being read by the DMA. */
    for (uint32_t i = 0; i < E83_DSHOT_CHANNELS; i++) {
        if ((chan_sel & (1U << i)) == 0U) {
            continue;
        }
        if ((sent_mask & (1U << i)) && now - last_start_us[i] < DSHOT_MIN_FRAME_US) {
            goto rejected;
        }
        uint32_t lane = i % DSHOT_LANES;
        uint8_t active = active_channel[lane];
        if (active != DSHOT_IDLE) {
            uint64_t elapsed = now - last_start_us[active];
            if (elapsed >= DSHOT_QUEUE_TIMEOUT_US || (elapsed >= DSHOT_MIN_FRAME_US && dshot_dma_active(lane))) {
                dshot_stop_all();
                goto rejected;
            }
            /* Separate actuator mappings can append idle channels to a lane. */
            for (uint8_t ch = active; ch != DSHOT_IDLE; ch = next_channel[ch]) {
                if (ch == i) {
                    goto rejected;
                }
            }
        }
    }
    for (uint32_t i = 0; i < E83_DSHOT_CHANNELS; i++) {
        if (chan_sel & (1U << i)) {
            uint16_t value = constrain_uint16(chan_val[index++], 1000U, 2000U);
            dshot_queue_channel(i, value);
            if (!enabled) {
                goto rejected;
            }
        }
    }
    rt_hw_interrupt_enable(level);
    return size;

rejected:
    rt_hw_interrupt_enable(level);
    return 0U;
}

rt_size_t drv_dshot_read(rt_uint16_t chan_sel, rt_uint16_t* chan_val, rt_size_t size)
{
    rt_base_t level = rt_hw_interrupt_disable();
    uint32_t index = 0U;

    if (!configured || chan_val == NULL || !dshot_valid_selection(chan_sel, size)) {
        rt_hw_interrupt_enable(level);
        return 0U;
    }
    for (uint32_t i = 0; i < E83_DSHOT_CHANNELS; i++) {
        if (chan_sel & (1U << i)) {
            chan_val[index++] = last_value[i];
        }
    }
    rt_hw_interrupt_enable(level);
    return size;
}
