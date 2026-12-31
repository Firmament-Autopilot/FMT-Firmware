/******************************************************************************
 * Copyright 2026 The Firmament Authors. All Rights Reserved.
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

#include "FMS.h"
#include "hal/actuator/actuator.h"
#include "module/syscmd/syscmd.h"

#define DSHOT_TEST_CHANNELS    4U
#define DSHOT_TEST_MASK        0x0FU
#define DSHOT_TEST_BANK_SIZE   (2U * DSHOT_TEST_CHANNELS)
#define DSHOT_TEST_BANK_MASK   ((1U << DSHOT_TEST_BANK_SIZE) - 1U)
#define DSHOT_TEST_STOP        1000U
#define DSHOT_TEST_INTERVAL_MS 2U
#define DSHOT_TEST_INIT_MS     2000U
#define DSHOT_TEST_DEFAULT_MS  3000U
#define DSHOT_TEST_MAX_MS      30000U
#define DSHOT_TEST_STOP_FRAMES 50U
#define DSHOT_TEST_SWEEP_MS    1000U
#define DSHOT_TEST_PATTERN_MS  250U
#define DSHOT_TEST_PWM_RANGE_INTERVAL_MS 3U
#define DSHOT_TEST_INPUT_SIZE  32U
#define DSHOT_TEST_RANGE_COUNT (2000U - DSHOT_TEST_STOP + 1U)
#define DSHOT_TEST_RANGE_GROUP 251U

static const uint16_t dshot_test_sweep_values[][DSHOT_TEST_CHANNELS] = {
    { 1050U, 1100U, 1150U, 1200U },
    { 1100U, 1150U, 1200U, 1050U },
    { 1150U, 1200U, 1050U, 1100U },
    { 1200U, 1050U, 1100U, 1150U },
    { 1100U, 1200U, 1150U, 1050U },
};

/* Logic-analyzer test: include STOP, throttle endpoints and the frame MSB
 * transition at 1488/1489. Each channel traverses all 20 values, offset by
 * five entries from the preceding channel so every update is distinguishable. */
static const uint16_t dshot_test_pattern_values[][DSHOT_TEST_CHANNELS] = {
    { 1000U, 1100U, 1488U, 1750U },
    { 1001U, 1128U, 1489U, 1800U },
    { 1002U, 1250U, 1500U, 1900U },
    { 1010U, 1320U, 1600U, 1999U },
    { 1050U, 1400U, 1700U, 2000U },
    { 1100U, 1488U, 1750U, 1000U },
    { 1128U, 1489U, 1800U, 1001U },
    { 1250U, 1500U, 1900U, 1002U },
    { 1320U, 1600U, 1999U, 1010U },
    { 1400U, 1700U, 2000U, 1050U },
    { 1488U, 1750U, 1000U, 1100U },
    { 1489U, 1800U, 1001U, 1128U },
    { 1500U, 1900U, 1002U, 1250U },
    { 1600U, 1999U, 1010U, 1320U },
    { 1700U, 2000U, 1050U, 1400U },
    { 1750U, 1000U, 1100U, 1488U },
    { 1800U, 1001U, 1128U, 1489U },
    { 1900U, 1002U, 1250U, 1500U },
    { 1999U, 1010U, 1320U, 1600U },
    { 2000U, 1050U, 1400U, 1700U },
};

MCN_DECLARE(control_output);
MCN_DECLARE(fms_output);

static void dshot_test_usage(void)
{
    console_printf("usage: dshot_test [main_out|aux_out] <channel 1-8> <value 1000-2000> [duration_ms 1-30000]\n");
    console_printf("       dshot_test [main_out|aux_out] sweep|pattern|range|stress\n");
    console_printf("Default: main_out, 3000 ms. Values are 1000-2000; 1000 is DShot STOP or the PWM minimum pulse.\n");
    console_printf("Pass aux_out before a mode to test A1-A8; modes without a device default to main_out (M1-M8).\n");
    console_printf("sweep: test channels 1-4, then 5-8, values 1050-1200.\n");
    console_printf("pattern: test channels 1-4, then 5-8 with 20 values from 1000-2000.\n");
    console_printf("range: every value 1000-2000 on every channel. PWM uses 3 ms per value to cover each 400 Hz frame.\n");
    console_printf("stress: 30 seconds of all-channel writes with a 2 ms delay between updates.\n");
    console_printf("Disconnect ESC signal wires. Use the logic analyzer only.\n");
    console_printf("Sends STOP for 2000 ms first; press any key to stop. Remove all propellers.\n");
}

static bool dshot_test_parse(const char* arg, unsigned min, unsigned max, unsigned* result)
{
    unsigned value = 0;

    if (*arg == '\0') {
        return false;
    }
    while (*arg != '\0') {
        if (*arg < '0' || *arg > '9') {
            return false;
        }
        value = value * 10U + (unsigned)(*arg++ - '0');
        if (value > max) {
            return false;
        }
    }
    if (value < min) {
        return false;
    }
    *result = value;
    return true;
}

static bool dshot_test_disarmed(void)
{
    FMS_Out_Bus fms_out;

    if (mcn_copy_from_hub(MCN_HUB(fms_output), &fms_out) != FMT_EOK) {
        console_printf("dshot_test: failed to read FMS status; stopping.\n");
        return false;
    }
    if (fms_out.status != VehicleStatus_Disarm) {
        console_printf("dshot_test: vehicle must stay Disarm; stopping.\n");
        return false;
    }
    return true;
}

static rt_device_t dshot_test_begin(const char* name, uint16_t mask, bool dshot_only)
{
    rt_device_t dev = rt_device_find(name);
    if (dev == NULL) {
        console_printf("dshot_test: %s not found.\n", name);
        return NULL;
    }
    actuator_dev_t act = (actuator_dev_t)dev;
    if ((act->config.protocol == ACT_PROTOCOL_DSHOT
         && ((act->config.dshot_config.speed != 300U && act->config.dshot_config.speed != 600U)
             || act->config.dshot_config.telem_req))
        || (act->config.protocol != ACT_PROTOCOL_DSHOT && (dshot_only || act->config.protocol != ACT_PROTOCOL_PWM))) {
        console_printf("dshot_test: %s must use PWM or DShot300/600 without telemetry.\n", name);
        return NULL;
    }
    if ((act->chan_mask & mask) != mask) {
        console_printf("dshot_test: selected channels unavailable.\n");
        return NULL;
    }
    if (!(dev->flag & RT_DEVICE_FLAG_ACTIVATED) || dev->ref_count == 0 || act->suspend) {
        console_printf("dshot_test: %s must be initialized, opened and active by system startup.\n", name);
        return NULL;
    }
    if (!dshot_test_disarmed()) {
        return NULL;
    }

    /* Do not take over a topic already held by another test or command. */
    rt_enter_critical();
    if (MCN_HUB(control_output)->suspend) {
        rt_exit_critical();
        console_printf("dshot_test: control_output is already suspended.\n");
        return NULL;
    }
    mcn_suspend(MCN_HUB(control_output));
    rt_exit_critical();

    syscmd_flush();
    if (act->config.protocol == ACT_PROTOCOL_DSHOT) {
        console_printf("dshot_test: %s DShot%u, channel mask 0x%x.\n", name, (unsigned)act->config.dshot_config.speed, mask);
    } else {
        console_printf("dshot_test: %s PWM%uHz, channel mask 0x%x.\n", name, (unsigned)act->config.pwm_config.pwm_freq, mask);
    }
    return dev;
}

static int dshot_test_finish(rt_device_t dev, uint16_t mask, int result, bool cancelled)
{
    uint16_t stop[DSHOT_TEST_BANK_SIZE];
    unsigned count = mask == DSHOT_TEST_BANK_MASK ? DSHOT_TEST_BANK_SIZE : DSHOT_TEST_CHANNELS;
    for (unsigned channel = 0; channel < count; channel++) {
        stop[channel] = DSHOT_TEST_STOP;
    }
    unsigned stop_failures = 0;

    /* Attempt every STOP frame even when an earlier write failed. */
    for (unsigned i = 0; i < DSHOT_TEST_STOP_FRAMES; i++) {
        if (rt_device_write(dev, mask, stop, count) != count) {
            stop_failures++;
        }
        systime_msleep(DSHOT_TEST_INTERVAL_MS);
    }
    mcn_resume(MCN_HUB(control_output));

    if (stop_failures != 0U) {
        console_printf("dshot_test: %u/%u final 1000-value writes failed; check the output.\n",
                       stop_failures,
                       DSHOT_TEST_STOP_FRAMES);
        console_printf("dshot_test: FAILED; control_output resumed.\n");
        return EXIT_FAILURE;
    }
    console_printf("dshot_test: %s; final 1000 values sent and control_output resumed.\n",
                   result != EXIT_SUCCESS ? "FAILED" : (cancelled ? "cancelled" : "complete"));
    return result;
}

static int dshot_test_run(rt_device_t dev, unsigned offset, const uint16_t values[][DSHOT_TEST_CHANNELS], unsigned steps, unsigned step_ms, bool* cancelled)
{
    uint16_t bank[DSHOT_TEST_BANK_SIZE];
    for (unsigned channel = 0; channel < DSHOT_TEST_BANK_SIZE; channel++) {
        bank[channel] = DSHOT_TEST_STOP;
    }
    uint32_t start_ms = systime_now_ms();
    uint32_t elapsed_ms = 0U;
    unsigned previous_step = steps;

    do {
        unsigned step = elapsed_ms / step_ms;

        if (syscmd_has_input()) {
            syscmd_flush();
            *cancelled = true;
            return EXIT_SUCCESS;
        }
        if (!dshot_test_disarmed()) {
            return EXIT_FAILURE;
        }
        if (steps > 1U && step != previous_step) {
            console_printf("dshot_test: step %u/%u, values=[%u, %u, %u, %u].\n",
                           step + 1U,
                           steps,
                           (unsigned)values[step][0],
                           (unsigned)values[step][1],
                           (unsigned)values[step][2],
                           (unsigned)values[step][3]);
            previous_step = step;
        }
        memcpy(&bank[offset], values[step], sizeof(values[step]));
        if (rt_device_write(dev, DSHOT_TEST_BANK_MASK, bank, DSHOT_TEST_BANK_SIZE) != DSHOT_TEST_BANK_SIZE) {
            console_printf("dshot_test: output write failed.\n");
            return EXIT_FAILURE;
        }
        systime_msleep(DSHOT_TEST_INTERVAL_MS);
        /* Use one time origin so scheduling delays do not accumulate per step. */
        elapsed_ms = (uint32_t)(systime_now_ms() - start_ms);
    } while (elapsed_ms < steps * step_ms);

    return EXIT_SUCCESS;
}

static int dshot_test_run_groups(rt_device_t dev,
                                 const uint16_t values[][DSHOT_TEST_CHANNELS],
                                 unsigned steps,
                                 unsigned step_ms,
                                 bool* cancelled)
{
    for (unsigned offset = 0; offset < DSHOT_TEST_BANK_SIZE; offset += DSHOT_TEST_CHANNELS) {
        int result = dshot_test_run(dev, offset, values, steps, step_ms, cancelled);
        if (result != EXIT_SUCCESS || *cancelled) {
            return result;
        }
    }

    return EXIT_SUCCESS;
}

static int dshot_test_run_range(rt_device_t dev, bool is_dshot, bool* cancelled)
{
    uint16_t bank[DSHOT_TEST_BANK_SIZE];
    unsigned step = 0U;
    unsigned interval_ms = is_dshot ? DSHOT_TEST_INTERVAL_MS : DSHOT_TEST_PWM_RANGE_INTERVAL_MS;

    for (unsigned offset = 0; offset < DSHOT_TEST_BANK_SIZE; offset += DSHOT_TEST_CHANNELS) {
        for (unsigned channel = 0; channel < DSHOT_TEST_BANK_SIZE; channel++) {
            bank[channel] = DSHOT_TEST_STOP;
        }

        for (step = 0U; step < DSHOT_TEST_RANGE_COUNT; step++) {
            if (syscmd_has_input()) {
                syscmd_flush();
                *cancelled = true;
                return EXIT_SUCCESS;
            }
            if (!dshot_test_disarmed()) {
                return EXIT_FAILURE;
            }

            for (unsigned channel = 0; channel < DSHOT_TEST_CHANNELS; channel++) {
                unsigned value = DSHOT_TEST_STOP
                                 + (step + channel * DSHOT_TEST_RANGE_GROUP) % DSHOT_TEST_RANGE_COUNT;
                bank[offset + channel] = (uint16_t)value;
            }

            if (rt_device_write(dev, DSHOT_TEST_BANK_MASK, bank, DSHOT_TEST_BANK_SIZE) != DSHOT_TEST_BANK_SIZE) {
                console_printf("dshot_test: range scan write failed at group %u, step %u.\n",
                               offset / DSHOT_TEST_CHANNELS + 1U,
                               step + 1U);
                return EXIT_FAILURE;
            }

            if (step % 100U == 0U) {
                console_printf("dshot_test: range group %u/2, step %u/%u.\n",
                               offset / DSHOT_TEST_CHANNELS + 1U,
                               step + 1U,
                               DSHOT_TEST_RANGE_COUNT);
            }
            systime_msleep(interval_ms);
        }
    }

    return EXIT_SUCCESS;
}

static int dshot_test_run_stress(rt_device_t dev, bool* cancelled)
{
    uint16_t bank[DSHOT_TEST_BANK_SIZE];
    uint32_t start_ms = systime_now_ms();
    uint32_t elapsed_ms = 0U;
    unsigned step = 0U;

    do {
        if (syscmd_has_input()) {
            syscmd_flush();
            *cancelled = true;
            return EXIT_SUCCESS;
        }
        if (!dshot_test_disarmed()) {
            return EXIT_FAILURE;
        }

        for (unsigned channel = 0; channel < DSHOT_TEST_BANK_SIZE; channel++) {
            unsigned value = DSHOT_TEST_STOP
                             + (step * 31U + channel * DSHOT_TEST_RANGE_GROUP) % DSHOT_TEST_RANGE_COUNT;
            bank[channel] = (uint16_t)value;
        }

        if (rt_device_write(dev, DSHOT_TEST_BANK_MASK, bank, DSHOT_TEST_BANK_SIZE) != DSHOT_TEST_BANK_SIZE) {
            console_printf("dshot_test: stress write failed at update %u.\n", step + 1U);
            return EXIT_FAILURE;
        }

        if (step % 1000U == 0U) {
            console_printf("dshot_test: stress update %u.\n", step + 1U);
        }
        step++;
        systime_msleep(DSHOT_TEST_INTERVAL_MS);
        elapsed_ms = (uint32_t)(systime_now_ms() - start_ms);
    } while (elapsed_ms < DSHOT_TEST_MAX_MS);

    console_printf("dshot_test: stress sent %u all-channel updates in %u ms (%u updates/s average).\n",
                   step,
                   elapsed_ms,
                   elapsed_ms != 0U ? step * 1000U / elapsed_ms : 0U);
    return EXIT_SUCCESS;
}

static int dshot_test(int argc, char** argv)
{
    const char* name = "main_out";
    if (argc > 1 && (STRING_COMPARE(argv[1], "main_out") || STRING_COMPARE(argv[1], "aux_out"))) {
        name = argv[1];
        argv++;
        argc--;
    }
    unsigned channel = 0U;
    unsigned value = DSHOT_TEST_STOP;
    unsigned duration_ms = DSHOT_TEST_DEFAULT_MS;
    uint16_t values[DSHOT_TEST_CHANNELS] = { DSHOT_TEST_STOP, DSHOT_TEST_STOP, DSHOT_TEST_STOP, DSHOT_TEST_STOP };
    const uint16_t stop[DSHOT_TEST_CHANNELS] = { DSHOT_TEST_STOP, DSHOT_TEST_STOP, DSHOT_TEST_STOP, DSHOT_TEST_STOP };
    bool cancelled = false;
    bool sweep = argc == 2 && STRING_COMPARE(argv[1], "sweep");
    bool pattern = argc == 2 && STRING_COMPARE(argv[1], "pattern");
    bool range = argc == 2 && STRING_COMPARE(argv[1], "range");
    bool stress = argc == 2 && STRING_COMPARE(argv[1], "stress");
    int result;

    if (argc == 2 && (STRING_COMPARE(argv[1], "-h") || STRING_COMPARE(argv[1], "--help"))) {
        dshot_test_usage();
        return EXIT_SUCCESS;
    }
    if (!sweep && !pattern && !range && !stress) {
        if (argc < 3 || argc > 4
            || !dshot_test_parse(argv[1], 1U, DSHOT_TEST_BANK_SIZE, &channel)
            || !dshot_test_parse(argv[2], DSHOT_TEST_STOP, 2000U, &value)
            || (argc == 4 && !dshot_test_parse(argv[3], 1U, DSHOT_TEST_MAX_MS, &duration_ms))) {
            dshot_test_usage();
            return EXIT_FAILURE;
        }
    }

    unsigned offset = channel > DSHOT_TEST_CHANNELS ? DSHOT_TEST_CHANNELS : 0U;
    rt_device_t dev = dshot_test_begin(name, DSHOT_TEST_BANK_MASK, false);
    if (dev == NULL) {
        return EXIT_FAILURE;
    }
    if (range) {
        unsigned interval_ms = ((actuator_dev_t)dev)->config.protocol == ACT_PROTOCOL_DSHOT
                                   ? DSHOT_TEST_INTERVAL_MS
                                   : DSHOT_TEST_PWM_RANGE_INTERVAL_MS;
        unsigned duration_ms = DSHOT_TEST_INIT_MS + 2U * DSHOT_TEST_RANGE_COUNT * interval_ms
                               + DSHOT_TEST_STOP_FRAMES * DSHOT_TEST_INTERVAL_MS;
        console_printf("dshot_test: LOGIC ANALYZER ONLY. Each channel scans every value from 1000 through 2000.\n");
        console_printf("Capture %s for approximately %u seconds including initialization and final 1000 values.\n",
                       name, (duration_ms + 999U) / 1000U);
    } else if (stress) {
        console_printf("dshot_test: LOGIC ANALYZER ONLY. 30-second all-channel test with a 2 ms delay between writes.\n");
        console_printf("Capture %s for approximately 32 seconds including initialization and final 1000 values.\n", name);
    } else if (pattern) {
        console_printf("dshot_test: LOGIC ANALYZER ONLY. Disconnect ESC signal wires: pattern includes full-scale value (2000).\n");
        console_printf("Eight-channel pattern: 20 values per channel for 10000 ms; capture %s for 12 seconds.\n", name);
    } else if (sweep) {
        console_printf("dshot_test: LOGIC ANALYZER ONLY. Eight-channel sweep for 10000 ms; capture %s for 12 seconds.\n", name);
    } else {
        console_printf("dshot_test: REMOVE PROPELLERS. %s channel %u, value %u, duration %u ms.\n",
                       name, channel,
                       value,
                       duration_ms);
    }
    console_printf("Sending value 1000 (DShot STOP / PWM minimum) for 2000 ms; press any key to stop.\n");
    result = dshot_test_run(dev, offset, &stop, 1U, DSHOT_TEST_INIT_MS, &cancelled);
    if (result == EXIT_SUCCESS && !cancelled) {
        if (range) {
            result = dshot_test_run_range(dev,
                                          ((actuator_dev_t)dev)->config.protocol == ACT_PROTOCOL_DSHOT,
                                          &cancelled);
        } else if (stress) {
            result = dshot_test_run_stress(dev, &cancelled);
        } else if (pattern) {
            result = dshot_test_run_groups(dev,
                                           dshot_test_pattern_values,
                                           sizeof(dshot_test_pattern_values) / sizeof(dshot_test_pattern_values[0]),
                                           DSHOT_TEST_PATTERN_MS,
                                           &cancelled);
        } else if (sweep) {
            result = dshot_test_run_groups(dev,
                                           dshot_test_sweep_values,
                                           sizeof(dshot_test_sweep_values) / sizeof(dshot_test_sweep_values[0]),
                                           DSHOT_TEST_SWEEP_MS,
                                           &cancelled);
        } else {
            values[(channel - 1U) % DSHOT_TEST_CHANNELS] = (uint16_t)value;
            console_printf("Testing channel %u; other seven channels remain STOP.\n", channel);
            result = dshot_test_run(dev, offset, &values, 1U, duration_ms, &cancelled);
        }
    }

    return dshot_test_finish(dev, DSHOT_TEST_BANK_MASK, result, cancelled);
}
MSH_CMD_EXPORT(dshot_test, timed DShot300 / 600 bench test on main_out or aux_out);

struct dshot_test_input {
    char line[DSHOT_TEST_INPUT_SIZE];
    unsigned length;
    bool discard;
};

/* Return true only for an explicit stop; commit values only after a valid line. */
static bool dshot_test_update(char* line, unsigned* value)
{
    char* arg = line;
    char* end = line + strlen(line);
    unsigned next_value;

    while (end > line && (end[-1] == ' ' || end[-1] == '\t')) {
        *--end = '\0';
    }
    while (*arg == ' ' || *arg == '\t') {
        arg++;
    }
    if (*arg == '\0') {
        return false;
    }
    if (strncmp(arg, "dshot", 5) == 0 && (arg[5] == ' ' || arg[5] == '\t')) {
        arg += 5;
        while (*arg == ' ' || *arg == '\t') {
            arg++;
        }
    }
    if (STRING_COMPARE(arg, "stop") || STRING_COMPARE(arg, "q")) {
        return true;
    }
    if (dshot_test_parse(arg, DSHOT_TEST_STOP, 2000U, &next_value)) {
        *value = next_value;
        console_printf("dshot: requested aux_out 1-4 = %u.\n", *value);
    } else {
        console_printf("dshot: enter 1000-2000 or dshot <value>; stop/Ctrl+C to exit. Value unchanged.\n");
    }
    return false;
}

static bool dshot_test_poll(struct dshot_test_input* input, unsigned* value)
{
    char ch;

    /* Bound work per frame even if the terminal keeps receiving data. */
    for (unsigned i = 0; i < DSHOT_TEST_INPUT_SIZE && syscmd_try_getc(&ch); i++) {
        if (ch == '\003') {
            console_printf("^C\n");
            return true;
        }
        if (ch == '\r' || ch == '\n') {
            if (input->discard) {
                console_printf("\ndshot: invalid or too long input; value unchanged.\n");
            } else if (input->length != 0U) {
                console_printf("\n");
                input->line[input->length] = '\0';
                if (dshot_test_update(input->line, value)) {
                    return true;
                }
            }
            input->length = 0U;
            input->discard = false;
        } else if (ch == '\b' || ch == '\177') {
            if (!input->discard && input->length != 0U) {
                input->length--;
                console_printf("\b \b");
            }
        } else if (!input->discard) {
            if (((ch >= ' ' && ch <= '~') || ch == '\t') && input->length < sizeof(input->line) - 1U) {
                input->line[input->length++] = ch;
                console_printf("%c", ch);
            } else {
                /* Never execute a truncated prefix, including after backspace. */
                input->discard = true;
            }
        }
    }
    return false;
}

/* Strong board implementation of the optional numeric `dshot` command. */
int dshot_test_continuous(unsigned value)
{
    struct dshot_test_input input = { 0 };
    uint16_t values[DSHOT_TEST_CHANNELS];
    bool initializing = true;
    int result = EXIT_SUCCESS;

    if (value < DSHOT_TEST_STOP || value > 2000U) {
        return EXIT_FAILURE;
    }
    rt_device_t dev = dshot_test_begin("aux_out", DSHOT_TEST_MASK, true);
    if (dev == NULL) {
        return EXIT_FAILURE;
    }
    console_printf("dshot: REMOVE PROPELLERS. Continuous aux_out 1-4, requested value %u.\n", value);
    console_printf("Enter 1000-2000 or dshot <value>, then Enter, to update all four channels.\n");
    console_printf("stop, dshot stop, q or Ctrl+C exits. No timeout; terminal disconnect does not stop output.\n");
    console_printf("Sending all-channel STOP for 2000 ms first; updates are applied after initialization.\n");
    uint32_t start_ms = systime_now_ms();

    for (;;) {
        if (dshot_test_poll(&input, &value)) {
            break;
        }
        if (!dshot_test_disarmed()) {
            result = EXIT_FAILURE;
            break;
        }
        if (initializing && (uint32_t)(systime_now_ms() - start_ms) >= DSHOT_TEST_INIT_MS) {
            initializing = false;
            console_printf("dshot: continuous output active, aux_out 1-4 = %u.\n", value);
        }
        for (unsigned i = 0; i < DSHOT_TEST_CHANNELS; i++) {
            values[i] = initializing ? DSHOT_TEST_STOP : (uint16_t)value;
        }
        if (rt_device_write(dev, DSHOT_TEST_MASK, values, DSHOT_TEST_CHANNELS) != DSHOT_TEST_CHANNELS) {
            console_printf("dshot: aux_out write failed.\n");
            result = EXIT_FAILURE;
            break;
        }
        systime_msleep(DSHOT_TEST_INTERVAL_MS);
    }

    result = dshot_test_finish(dev, DSHOT_TEST_MASK, result, true);
    syscmd_flush();
    return result;
}
