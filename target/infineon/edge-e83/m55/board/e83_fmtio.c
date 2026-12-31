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
#include <string.h>

#include "board.h"
#include "hal/actuator/actuator.h"
#include "module/fmtio/fmtio.h"
#ifdef FMTIO_USING_DSHOT
    #include "../../drivers/e83_fmtio_protocol.h"

#define ACK_ATTEMPTS   3U
#define ACK_TIMEOUT_MS 100U

/* FMTIO owns the parser for the entire request. Only configuration and
 * control need an ACK. Periodic output never waits for one. */
static uint16_t sequence;
static uint8_t expected_command;
static bool received;
static fmt_err_t ack_result;
static bool supports_ack;
static bool use_dshot;
static bool output_ready;

static enum {
    OUTPUT_UNCONFIGURED,
    OUTPUT_OPEN_FAILED,
    OUTPUT_DISABLED,
    OUTPUT_ENABLED
} output_state;

void fmtio_output_rx(const struct IOPacket* pkt)
{
    e83_output_ack_t ack;
    if (pkt->code != E83_IO_CODE_OUTPUT_ACK || pkt->len != sizeof(ack)) {
        return;
    }
    memcpy(&ack, pkt->data, sizeof(ack));
    if (ack.sequence == sequence && ack.command == expected_command) {
        ack_result = ack.result == FMT_EOK ? FMT_EOK : FMT_ERROR;
        received = true;
    }
}

static fmt_err_t request_ack(uint8_t code, uint16_t value)
{
    bool probe = code == IO_CODE_DBG_TEXT;
    expected_command = probe ? E83_IO_CAPABILITY_COMMAND : code;
    rt_tick_t timeout = rt_tick_from_millisecond(ACK_TIMEOUT_MS);
    for (unsigned attempt = 0; attempt < ACK_ATTEMPTS; attempt++) {
        sequence++;
        received = false;
        fmt_err_t result;
        if (probe) {
            /* Old peers ignore unknown debug messages. Never probe by
             * changing the length of their PWM configuration packet. */
            e83_output_capability_request_t query = {
                .sequence = sequence,
                .signature = E83_IO_CAPABILITY_SIGNATURE
            };
            result = send_io_cmd(code, &query, sizeof(query));
        } else {
            e83_output_request_t request = { .value = value, .sequence = sequence };
            result = send_io_cmd(code, &request, sizeof(request));
        }
        if (result != FMT_EOK) {
            return result;
        }
        rt_tick_t start = rt_tick_get();
        while (!received) {
            rt_tick_t elapsed = rt_tick_get() - start;
            if (elapsed >= timeout || fmtio_receive(timeout - elapsed) != FMT_EOK) {
                break;
            }
        }
        if (received) {
            return ack_result;
        }
    }
    return FMT_ETIMEOUT;
}

static fmt_err_t configure(const struct actuator_configure* cfg)
{
    output_ready = false;
    bool dshot = cfg->protocol == ACT_PROTOCOL_DSHOT;
    uint16_t rate = dshot ? cfg->dshot_config.speed : cfg->pwm_config.pwm_freq;
    if ((dshot && ((rate != 300U && rate != 600U) || cfg->dshot_config.telem_req))
        || (!dshot && (cfg->protocol != ACT_PROTOCOL_PWM || rate < 50U || rate > 400U))) {
        return FMT_EINVAL;
    }
    if (!supports_ack) {
        fmt_err_t result = request_ack(IO_CODE_DBG_TEXT, 0U);
        if (result != FMT_EOK && (dshot || result != FMT_ETIMEOUT)) {
            return result;
        }
        supports_ack = result == FMT_EOK;
    }
    use_dshot = dshot;
    if (!supports_ack) {
        IO_ActuatorConfig legacy = { .pwm_freq = rate };
        return send_io_cmd(IO_CODE_CONFIG_ACTUATOR, &legacy, sizeof(legacy));
    }
    return request_ack(dshot ? IO_CODE_CONFIG_DSHOT : IO_CODE_CONFIG_ACTUATOR, rate);
}

static fmt_err_t control(bool enable)
{
    uint8_t code = use_dshot ? IO_CODE_CTRL_DSHOT : IO_CODE_CTRL_ACTUATOR;
    uint8_t legacy = enable;
    fmt_err_t result = supports_ack ? request_ack(code, enable) : send_io_cmd(code, &legacy, sizeof(legacy));
    output_ready = enable && result == FMT_EOK;
    if (enable && result != FMT_EOK) {
        /* The remote enable may have succeeded before its reply was lost. */
        uint8_t disable = 0;
        (void)send_io_cmd(code, &disable, sizeof(disable));
    }
    return result;
}

fmt_err_t fmtio_output_configure(const struct actuator_configure* cfg)
{
    fmt_err_t result = configure(cfg);
    if (result != FMT_EOK) {
        output_state = OUTPUT_OPEN_FAILED;
    } else if (output_state == OUTPUT_ENABLED) {
        result = control(true);
    } else {
        output_state = OUTPUT_DISABLED;
    }
    return result;
}

fmt_err_t fmtio_output_control(bool enable)
{
    fmt_err_t result = control(enable);
    if (!enable) {
        output_state = OUTPUT_DISABLED;
    } else {
        output_state = result == FMT_EOK ? OUTPUT_ENABLED : OUTPUT_OPEN_FAILED;
    }
    return result;
}

fmt_err_t fmtio_output_sync(actuator_dev_t dev)
{
    if (output_state == OUTPUT_UNCONFIGURED) {
        return FMT_EOK;
    }
    if (output_state == OUTPUT_OPEN_FAILED && !dev->parent.ref_count) {
        /* If init succeeded but enable failed, open skips init on retry. */
        if (dev->parent.flag & RT_DEVICE_FLAG_ACTIVATED) {
            FMT_TRY(configure(&dev->config));
        }
        return rt_device_open(&dev->parent, RT_DEVICE_OFLAG_RDWR) == RT_EOK ? FMT_EOK : FMT_ERROR;
    }
    FMT_TRY(configure(&dev->config));
    return control(output_state == OUTPUT_ENABLED);
}

fmt_err_t fmtio_output_write(const struct actuator_configure* cfg, uint16_t* data, uint16_t len)
{
    if (!output_ready) {
        return FMT_EBUSY;
    }
    return send_io_cmd(cfg->protocol == ACT_PROTOCOL_DSHOT ? IO_CODE_W_DSHOT : IO_CODE_W_ACTUATOR, data, len);
}

#endif /* FMTIO_USING_DSHOT */
