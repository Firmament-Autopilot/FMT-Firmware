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
#include <firmament.h>

#include "cy_sysclk.h"
#include "cy_tcpwm.h"
#include "cycfg_peripheral_clocks.h"
#include "cycfg_peripherals.h"
#include "hal/actuator/actuator.h"

#ifdef BSP_USING_DSHOT
    #include "drv_dshot.h"
#endif

// #define DRV_DBG(...)          console_printf(__VA_ARGS__)
#define DRV_DBG(...)

#define PWM_FREQ_50HZ         (50U)
#define PWM_FREQ_125HZ        (125U)
#define PWM_FREQ_250HZ        (250U)
#define PWM_FREQ_400HZ        (400U)
#define PWM_MIN_PULSE_US      (1000U)

/* The existing /1 peripheral clock with a local /32 prescaler resolves
 * each microsecond and still fits a 50 Hz period in 16 bits. */
#define PWM_CLOCK_PRESCALER   CY_TCPWM_PWM_PRESCALER_DIVBY_32
#define PWM_CLOCK_DIVIDER     CYBSP_USB_OS_TIMER_CLK_DIV_NUM
#define TIMER_FREQUENCY_HZ    (100000000U / 32U)

#define MAIN_PWM_CHAN         (8U)
#define AUX_PWM_CHAN          (8U)
#define PWM_DEFAULT_FREQUENCY PWM_FREQ_50HZ

#if defined(COMPONENT_CM55) || defined(CORE_NAME_CM55_0)
    #define PWM_USE_MAIN_OUT (1U)
    #define PWM_USE_AUX_OUT  (0U)
#elif defined(COMPONENT_CM33) || defined(CORE_NAME_CM33_0)
    #define PWM_USE_MAIN_OUT (0U)
    #define PWM_USE_AUX_OUT  (1U)
#else
    #define PWM_USE_MAIN_OUT (1U)
    #define PWM_USE_AUX_OUT  (1U)
#endif

#define PWM_MAIN_CH1_CNT   (271U)
#define PWM_MAIN_CH2_CNT   (264U)
#define PWM_MAIN_CH3_CNT   (265U)
#define PWM_MAIN_CH4_CNT   (266U)
#define PWM_MAIN_CH5_CNT   (267U)
#define PWM_MAIN_CH6_CNT   (269U)
#define PWM_MAIN_CH7_CNT   (273U)
#define PWM_MAIN_CH8_CNT   (275U)

#define PWM_AUX_CH9_CNT    (258U)
#define PWM_AUX_CH10_CNT   (259U)
#define PWM_AUX_CH11_CNT   (260U)
#define PWM_AUX_CH12_CNT   (5U)
#define PWM_AUX_CH13_CNT   (278U)
#define PWM_AUX_CH14_CNT   (279U)
#define PWM_AUX_CH15_CNT   (4U)
#define PWM_AUX_CH16_CNT   (261U)

#define PWM_CH_MASK(n)     ((rt_uint16_t)(((n) >= 16U) ? 0xFFFFU : ((1UL << (n)) - 1UL)))

struct pwm_channel {
    TCPWM_Type* base;
    uint32_t cnt_num;
    const cy_stc_tcpwm_pwm_config_t* pwm_config;
};

struct pwm_group {
    const struct pwm_channel* channels;
    uint8_t num_channels;
    uint32_t* freq_hz;
    float* dc_cache;
};

static uint32_t main_pwm_freq = PWM_DEFAULT_FREQUENCY;
static uint32_t aux_pwm_freq = PWM_DEFAULT_FREQUENCY;
static float main_pwm_dc[MAIN_PWM_CHAN];
static float aux_pwm_dc[AUX_PWM_CHAN];
static uint16_t main_pwm_init_val[MAIN_PWM_CHAN];
static uint16_t aux_pwm_init_val[AUX_PWM_CHAN];

static const struct pwm_channel main_pwm_channels[MAIN_PWM_CHAN] = {
    { .base = TCPWM0, .cnt_num = PWM_MAIN_CH1_CNT, .pwm_config = &tcpwm_0_group_1_cnt_15_config },
    { .base = TCPWM0, .cnt_num = PWM_MAIN_CH2_CNT, .pwm_config = &tcpwm_0_group_1_cnt_8_config },
    { .base = TCPWM0, .cnt_num = PWM_MAIN_CH3_CNT, .pwm_config = &tcpwm_0_group_1_cnt_9_config },
    { .base = TCPWM0, .cnt_num = PWM_MAIN_CH4_CNT, .pwm_config = &tcpwm_0_group_1_cnt_10_config },
    { .base = TCPWM0, .cnt_num = PWM_MAIN_CH5_CNT, .pwm_config = &tcpwm_0_group_1_cnt_11_config },
    { .base = TCPWM0, .cnt_num = PWM_MAIN_CH6_CNT, .pwm_config = &tcpwm_0_group_1_cnt_13_config },
    { .base = TCPWM0, .cnt_num = PWM_MAIN_CH7_CNT, .pwm_config = &tcpwm_0_group_1_cnt_17_config },
    { .base = TCPWM0, .cnt_num = PWM_MAIN_CH8_CNT, .pwm_config = &tcpwm_0_group_1_cnt_19_config },
};

static const struct pwm_channel aux_pwm_channels[AUX_PWM_CHAN] = {
    { .base = TCPWM0, .cnt_num = PWM_AUX_CH9_CNT, .pwm_config = &tcpwm_0_group_1_cnt_2_config },
    { .base = TCPWM0, .cnt_num = PWM_AUX_CH10_CNT, .pwm_config = &tcpwm_0_group_1_cnt_3_config },
    { .base = TCPWM0, .cnt_num = PWM_AUX_CH11_CNT, .pwm_config = &tcpwm_0_group_1_cnt_4_config },
    { .base = TCPWM0, .cnt_num = PWM_AUX_CH12_CNT, .pwm_config = &tcpwm_0_group_0_cnt_5_config },
    { .base = TCPWM0, .cnt_num = PWM_AUX_CH13_CNT, .pwm_config = &tcpwm_0_group_1_cnt_22_config },
    { .base = TCPWM0, .cnt_num = PWM_AUX_CH14_CNT, .pwm_config = &tcpwm_0_group_1_cnt_23_config },
    { .base = TCPWM0, .cnt_num = PWM_AUX_CH15_CNT, .pwm_config = &tcpwm_0_group_0_cnt_4_config },
    { .base = TCPWM0, .cnt_num = PWM_AUX_CH16_CNT, .pwm_config = &tcpwm_0_group_1_cnt_5_config },
};

static struct pwm_group main_pwm_group = {
    .channels = main_pwm_channels,
    .num_channels = MAIN_PWM_CHAN,
    .freq_hz = &main_pwm_freq,
    .dc_cache = main_pwm_dc,
};

static struct pwm_group aux_pwm_group = {
    .channels = aux_pwm_channels,
    .num_channels = AUX_PWM_CHAN,
    .freq_hz = &aux_pwm_freq,
    .dc_cache = aux_pwm_dc,
};

static rt_err_t pwm_get_clk_dst(uint32_t cnt_num, en_clk_dst_t* clk_dst)
{
    switch (cnt_num) {
    case 2U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN2;
        break;
    case 3U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN3;
        break;
    case 4U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN4;
        break;
    case 5U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN5;
        break;
    case 6U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN6;
        break;
    case 7U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN7;
        break;
    case 260U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN260;
        break;
    case 261U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN261;
        break;
    case 258U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN258;
        break;
    case 259U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN259;
        break;
    case 264U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN264;
        break;
    case 265U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN265;
        break;
    case 266U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN266;
        break;
    case 267U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN267;
        break;
    case 269U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN269;
        break;
    case 271U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN271;
        break;
    case 273U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN273;
        break;
    case 275U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN275;
        break;
    case 278U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN278;
        break;
    case 279U:
        *clk_dst = (en_clk_dst_t)PCLK_TCPWM0_CLOCK_COUNTER_EN279;
        break;
    default:
        return RT_EINVAL;
    }

    return RT_EOK;
}

static rt_err_t pwm_assign_clock(uint32_t cnt_num)
{
    en_clk_dst_t clk_dst;
    cy_en_sysclk_status_t clk_ret;

    if (pwm_get_clk_dst(cnt_num, &clk_dst) != RT_EOK) {
        DRV_DBG("unsupported tcpwm counter: %u\n", cnt_num);
        return RT_EINVAL;
    }

    clk_ret = Cy_SysClk_PeriPclkAssignDivider(clk_dst, CY_SYSCLK_DIV_8_BIT, PWM_CLOCK_DIVIDER);
    if (clk_ret != CY_SYSCLK_SUCCESS) {
        DRV_DBG("assign clock divider failed for tcpwm counter: %u\n", cnt_num);
        return RT_ERROR;
    }

    return RT_EOK;
}

static rt_bool_t pwm_counter_seen(const uint32_t* list, uint8_t used, uint32_t cnt_num)
{
    for (uint8_t i = 0; i < used; i++) {
        if (list[i] == cnt_num) {
            return RT_TRUE;
        }
    }

    return RT_FALSE;
}

static uint32_t pwm_arr_by_freq(uint32_t freq_hz)
{
    if (freq_hz == 0U) {
        return 1U;
    }

    return TIMER_FREQUENCY_HZ / freq_hz;
}

static float pwm_val_to_dc(uint16_t pulse_us, uint32_t freq_hz)
{
    uint16_t pulse = pulse_us;

    if (pulse < 1000) {
        pulse = 1000;
    } else if (pulse > 2000) {
        pulse = 2000;
    }

    return (float)pulse / (1000000.0f / (float)freq_hz);
}

static uint16_t pwm_dc_to_val(float dc, uint32_t freq_hz)
{
    float pulse_us = (1000000.0f / (float)freq_hz) * dc;

    if (pulse_us < 0.0f) {
        pulse_us = 0.0f;
    }
    if (pulse_us > 65535.0f) {
        pulse_us = 65535.0f;
    }

    return (uint16_t)(pulse_us + 0.5f);
}

static void pwm_read_channel(struct pwm_group* group, uint8_t chan_id, float* dc)
{
    *dc = group->dc_cache[chan_id];
}

static void pwm_write_channel(struct pwm_group* group, uint8_t chan_id, float dc)
{
    const struct pwm_channel* pwm;
    uint32_t arr;
    uint32_t compare;

    if (chan_id >= group->num_channels) {
        return;
    }

    if (dc < 0.0f) {
        dc = 0.0f;
    }
    if (dc > 1.0f) {
        dc = 1.0f;
    }

    pwm = &group->channels[chan_id];
    arr = pwm_arr_by_freq(*group->freq_hz);
    compare = (uint32_t)((float)arr * dc + 0.5f);

    if (compare > arr) {
        compare = arr;
    }

    /* A smaller live compare may already have passed, stretching this pulse
     * by an entire period. Commit both buffered values at terminal count. */
    Cy_TCPWM_PWM_SetPeriod1(pwm->base, pwm->cnt_num, arr - 1U);
    Cy_TCPWM_PWM_SetCompare0BufVal(pwm->base, pwm->cnt_num, compare);
    if (Cy_TCPWM_PWM_GetStatus(pwm->base, pwm->cnt_num) & CY_TCPWM_PWM_STATUS_COUNTER_RUNNING) {
        Cy_TCPWM_TriggerCaptureOrSwap_Single(pwm->base, pwm->cnt_num);
        /* A previous swap can land between the buffer writes and this
         * trigger. In that case the old values are now in the buffers. */
        Cy_TCPWM_PWM_SetPeriod1(pwm->base, pwm->cnt_num, arr - 1U);
        Cy_TCPWM_PWM_SetCompare0BufVal(pwm->base, pwm->cnt_num, compare);
    } else {
        Cy_TCPWM_PWM_SetPeriod0(pwm->base, pwm->cnt_num, arr - 1U);
        Cy_TCPWM_PWM_SetCompare0Val(pwm->base, pwm->cnt_num, compare);
    }

    group->dc_cache[chan_id] = dc;
}

static rt_err_t pwm_set_frequency(struct pwm_group* group, uint16_t freq)
{
    if (freq < PWM_FREQ_50HZ || freq > PWM_FREQ_400HZ) {
        return RT_EINVAL;
    }

    *group->freq_hz = freq;

    for (uint8_t i = 0; i < group->num_channels; i++) {
        pwm_write_channel(group, i, group->dc_cache[i]);
    }

    return RT_EOK;
}

static rt_err_t pwm_config_group(actuator_dev_t dev, const struct actuator_configure* cfg, struct pwm_group* group)
{
    if (cfg->protocol != ACT_PROTOCOL_PWM) {
        return RT_EINVAL;
    }

    if (pwm_set_frequency(group, cfg->pwm_config.pwm_freq) != RT_EOK) {
        return RT_ERROR;
    }

    dev->config = *cfg;
    return RT_EOK;
}

static void pwm_set_group_safe_output(struct pwm_group* group)
{
    for (uint8_t i = 0; i < group->num_channels; i++) {
        // pwm_write_channel(group, i, safe_dc);
        pwm_write_channel(group, i, group == &main_pwm_group ? pwm_val_to_dc(main_pwm_init_val[i], *group->freq_hz) : pwm_val_to_dc(aux_pwm_init_val[i], *group->freq_hz));
    }
}

static void pwm_enable_group(struct pwm_group* group)
{
    uint32_t enabled_cnt[MAIN_PWM_CHAN + AUX_PWM_CHAN];
    uint8_t enabled_num = 0;

    for (uint8_t i = 0; i < group->num_channels; i++) {
        const struct pwm_channel* pwm = &group->channels[i];

        if (pwm_counter_seen(enabled_cnt, enabled_num, pwm->cnt_num)) {
            continue;
        }

        Cy_TCPWM_PWM_Enable(pwm->base, pwm->cnt_num);
        Cy_TCPWM_TriggerStart_Single(pwm->base, pwm->cnt_num);

        enabled_cnt[enabled_num++] = pwm->cnt_num;
    }
}

static void pwm_disable_group(struct pwm_group* group)
{
    uint32_t disabled_cnt[MAIN_PWM_CHAN + AUX_PWM_CHAN];
    uint8_t disabled_num = 0;

    for (uint8_t i = 0; i < group->num_channels; i++) {
        const struct pwm_channel* pwm = &group->channels[i];

        if (pwm_counter_seen(disabled_cnt, disabled_num, pwm->cnt_num)) {
            continue;
        }

        Cy_TCPWM_PWM_Disable(pwm->base, pwm->cnt_num);
        disabled_cnt[disabled_num++] = pwm->cnt_num;
    }
}

static rt_err_t pwm_control_group(int cmd, struct pwm_group* group, void* arg)
{
    switch (cmd) {
    case ACT_CMD_CHANNEL_ENABLE:
        /* Keep behavior consistent with STM32 implementation: apply 1000us before enabling outputs. */
        pwm_set_group_safe_output(group);
        pwm_enable_group(group);
        break;
    case ACT_CMD_CHANNEL_DISABLE:
        pwm_disable_group(group);
        break;
    case ACT_CMD_SET_INIT_VAL: {
        const struct actuator_init_value* init_val = (struct actuator_init_value*)arg;
        uint8_t index = 0;
        float safe_dc = pwm_val_to_dc(PWM_MIN_PULSE_US, *group->freq_hz);

        for (uint8_t i = 0; i < group->num_channels; i++) {
            pwm_write_channel(group, i, safe_dc);
        }

        if (group == &main_pwm_group) {
            for (uint8_t i = 0; i < MAIN_PWM_CHAN; i++) {
                if (init_val->chan_mask & (1 << i)) {
                    main_pwm_init_val[i] = init_val->value[index++];
                }
            }
        } else {
            for (uint8_t i = 0; i < AUX_PWM_CHAN; i++) {
                if (init_val->chan_mask & (1 << i)) {
                    aux_pwm_init_val[i] = init_val->value[index++];
                }
            }
        }
    } break;
    default:
        return RT_EINVAL;
    }

    return RT_EOK;
}

static rt_size_t pwm_read_group(rt_uint16_t chan_sel, rt_uint16_t* chan_val, rt_size_t size, struct pwm_group* group)
{
    rt_uint16_t* index = chan_val;
    float dc;

    for (uint8_t i = 0; i < group->num_channels; i++) {
        if ((chan_sel & (rt_uint16_t)(1U << i)) == 0U) {
            continue;
        }

        pwm_read_channel(group, i, &dc);
        *index++ = pwm_dc_to_val(dc, *group->freq_hz);
    }

    return size;
}

static rt_size_t pwm_write_group(rt_uint16_t chan_sel, const rt_uint16_t* chan_val, rt_size_t size, struct pwm_group* group)
{
    const rt_uint16_t* index = chan_val;

    for (uint8_t i = 0; i < group->num_channels; i++) {
        rt_uint16_t val;
        float dc;

        if ((chan_sel & (rt_uint16_t)(1U << i)) == 0U) {
            continue;
        }

        val = *index++;
        dc = pwm_val_to_dc(val, *group->freq_hz);
        pwm_write_channel(group, i, dc);
    }

    return size;
}

static rt_err_t output_config(actuator_dev_t dev, const struct actuator_configure* cfg)
{
#ifdef BSP_USING_DSHOT
    if (cfg->protocol == ACT_PROTOCOL_DSHOT) {
        rt_err_t ret = drv_dshot_configure(cfg);
        if (ret == RT_EOK) {
            dev->config = *cfg;
        }
        return ret;
    }
#endif
    return pwm_config_group(dev, cfg, dev->parent.user_data);
}

static rt_err_t output_control(actuator_dev_t dev, int cmd, void* arg)
{
#ifdef BSP_USING_DSHOT
    if (cmd == ACT_CMD_SET_PROTOCOL) {
        if (arg == NULL) {
            return RT_EINVAL;
        }

        int protocol = *(int*)arg;
        if (protocol != ACT_PROTOCOL_PWM && protocol != ACT_PROTOCOL_DSHOT) {
            return RT_EINVAL;
        }
        if (protocol == dev->config.protocol) {
            return RT_EOK;
        }
        /* TOML selects the protocol before the first device open. Reboot to
         * change protocols after initialization; clocks and DMA are shared. */
        if (dev->parent.flag & RT_DEVICE_FLAG_ACTIVATED) {
            return RT_EBUSY;
        }

        dev->config.protocol = protocol;
        return RT_EOK;
    }

    if (dev->config.protocol == ACT_PROTOCOL_DSHOT) {
        switch (cmd) {
        case ACT_CMD_CHANNEL_ENABLE:
            return drv_dshot_enable();
        case ACT_CMD_CHANNEL_DISABLE:
            return drv_dshot_disable();
        default:
            /* This backend supports throttle and stop frames only. */
            return RT_EINVAL;
        }
    }
#endif

    return pwm_control_group(cmd, dev->parent.user_data, arg);
}

static rt_size_t output_read(actuator_dev_t dev, rt_uint16_t chan_sel, rt_uint16_t* chan_val, rt_size_t size)
{
#ifdef BSP_USING_DSHOT
    if (dev->config.protocol == ACT_PROTOCOL_DSHOT) {
        return drv_dshot_read(chan_sel, chan_val, size);
    }
#endif

    return pwm_read_group(chan_sel, chan_val, size, dev->parent.user_data);
}

static rt_size_t output_write(actuator_dev_t dev, rt_uint16_t chan_sel, const rt_uint16_t* chan_val, rt_size_t size)
{
#ifdef BSP_USING_DSHOT
    if (dev->config.protocol == ACT_PROTOCOL_DSHOT) {
        /* Accept legacy full-width writes after the HAL masks this bank. */
        if (chan_sel == dev->chan_mask && size == ACT_CHAN_NUM) {
            rt_size_t count = dev->config.chan_num;
            return drv_dshot_write(chan_sel, chan_val, count) == count ? size : 0;
        }
        return drv_dshot_write(chan_sel, chan_val, size);
    }
#endif

    return pwm_write_group(chan_sel, chan_val, size, dev->parent.user_data);
}

static const struct actuator_ops output_ops = {
    .act_config = output_config,
    .act_control = output_control,
    .act_read = output_read,
    .act_write = output_write,
};

static struct actuator_device main_act_dev = {
    .chan_mask = PWM_CH_MASK(MAIN_PWM_CHAN),
    .range = { 1000, 2000 },
    .config = { .protocol = ACT_PROTOCOL_PWM,
                .chan_num = MAIN_PWM_CHAN,
                .pwm_config = { .pwm_freq = PWM_DEFAULT_FREQUENCY },
                .dshot_config = { .speed = 300, .telem_req = RT_FALSE } },
    .ops = &output_ops,
};

static struct actuator_device aux_act_dev = {
    .chan_mask = PWM_CH_MASK(AUX_PWM_CHAN),
    .range = { 1000, 2000 },
    .config = { .protocol = ACT_PROTOCOL_PWM,
                .chan_num = AUX_PWM_CHAN,
                .pwm_config = { .pwm_freq = PWM_DEFAULT_FREQUENCY },
                .dshot_config = { .speed = 300, .telem_req = RT_FALSE } },
    .ops = &output_ops,
};

rt_err_t drv_pwm_init(void)
{
    uint32_t initialized_cnt[MAIN_PWM_CHAN + AUX_PWM_CHAN];
    uint8_t initialized_num = 0;
    const struct pwm_group* groups[2];
    uint8_t groups_num = 0;

#if PWM_USE_MAIN_OUT
    groups[groups_num++] = &main_pwm_group;
#endif
#if PWM_USE_AUX_OUT
    groups[groups_num++] = &aux_pwm_group;
#endif

    for (uint8_t g = 0; g < groups_num; g++) {
        const struct pwm_group* group = groups[g];

        for (uint8_t i = 0; i < group->num_channels; i++) {
            const struct pwm_channel* pwm = &group->channels[i];
            cy_stc_tcpwm_pwm_config_t pwm_cfg;
            cy_en_tcpwm_status_t status;

            if (pwm_counter_seen(initialized_cnt, initialized_num, pwm->cnt_num)) {
                continue;
            }

            if (pwm_assign_clock(pwm->cnt_num) != RT_EOK) {
                return RT_ERROR;
            }

            pwm_cfg = *(pwm->pwm_config);
            pwm_cfg.clockPrescaler = PWM_CLOCK_PRESCALER;
            pwm_cfg.enableCompareSwap = true;
            pwm_cfg.enablePeriodSwap = true;
            pwm_cfg.swapInput = CY_TCPWM_INPUT_0;
            pwm_cfg.swapInputMode = CY_TCPWM_INPUT_RISINGEDGE;

            status = Cy_TCPWM_PWM_Init(pwm->base, pwm->cnt_num, &pwm_cfg);
            if (status != CY_TCPWM_SUCCESS) {
                DRV_DBG("Initialize TCPWM PWM counter %u failed\n", pwm->cnt_num);
                return RT_ERROR;
            }

            initialized_cnt[initialized_num++] = pwm->cnt_num;
        }
    }

    for (uint8_t i = 0; i < MAIN_PWM_CHAN; i++) {
        main_pwm_dc[i] = 0.0f;
    }

    for (uint8_t i = 0; i < AUX_PWM_CHAN; i++) {
        aux_pwm_dc[i] = 0.0f;
    }

#if !PWM_USE_MAIN_OUT
    (void)&main_act_dev;
#endif
#if !PWM_USE_AUX_OUT
    (void)&aux_act_dev;
    (void)&aux_pwm_group;
#endif

#if PWM_USE_MAIN_OUT
    pwm_control_group(ACT_CMD_CHANNEL_DISABLE, &main_pwm_group, NULL);
#endif
#if PWM_USE_AUX_OUT
    pwm_control_group(ACT_CMD_CHANNEL_DISABLE, &aux_pwm_group, NULL);
#endif

#if PWM_USE_MAIN_OUT
    RT_TRY(hal_actuator_register(&main_act_dev, "aux_out", RT_DEVICE_FLAG_RDWR, &main_pwm_group));
#endif
#if PWM_USE_AUX_OUT
    RT_TRY(hal_actuator_register(&aux_act_dev, "main_out", RT_DEVICE_FLAG_RDWR, &aux_pwm_group));
#endif

    DRV_DBG("E83 PWM driver initialized (register main:%u aux:%u)\n", PWM_USE_MAIN_OUT, PWM_USE_AUX_OUT);
    return RT_EOK;
}
