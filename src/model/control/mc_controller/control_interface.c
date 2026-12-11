/******************************************************************************
 * Copyright 2020 The Firmament Authors. All Rights Reserved.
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

#include <Controller.h>
#include <firmament.h>

#include "module/log/mlog.h"
#include "module/mavproxy/mavproxy.h"
#include "module/param/param.h"

#define TAG "Controller"

/* controller input topic */
MCN_DECLARE(fms_output);
MCN_DECLARE(ins_output);

/* controller output topic */
MCN_DEFINE(control_output, sizeof(Control_Out_Bus));

/* define parameters */
static param_t __param_list[] = {
    PARAM_FLOAT(MC_VEL_XY_P, 1.4),
    PARAM_FLOAT(MC_VEL_XY_I, 0.2),
    PARAM_FLOAT(MC_VEL_XY_D, 0.05),
    PARAM_FLOAT(MC_VEL_Z_P, 0.5),
    PARAM_FLOAT(MC_VEL_Z_I, 0.12),
    PARAM_FLOAT(MC_VEL_Z_D, 0.0),
    PARAM_FLOAT(MC_VEL_XY_I_MIN, -1),
    PARAM_FLOAT(MC_VEL_XY_I_MAX, 1),
    PARAM_FLOAT(MC_VEL_XY_D_MIN, -1),
    PARAM_FLOAT(MC_VEL_XY_D_MAX, 1),
    PARAM_FLOAT(MC_VEL_Z_I_MIN, -0.2),
    PARAM_FLOAT(MC_VEL_Z_I_MAX, 0.2),
    PARAM_FLOAT(MC_VEL_Z_D_MIN, -0.1),
    PARAM_FLOAT(MC_VEL_Z_D_MAX, 0.1),
    PARAM_FLOAT(MC_ROLL_P, 7),
    PARAM_FLOAT(MC_PITCH_P, 7),
    PARAM_FLOAT(MC_ROLL_PITCH_LIM, PI / 6),
    PARAM_FLOAT(MC_ROLLRATE_P, 0.15),
    PARAM_FLOAT(MC_PITCHRATE_P, 0.15),
    PARAM_FLOAT(MC_YAWRATE_P, 0.3),
    PARAM_FLOAT(MC_ROLLRATE_I, 0.15),
    PARAM_FLOAT(MC_PITCHRATE_I, 0.15),
    PARAM_FLOAT(MC_YAWRATE_I, 0.3),
    PARAM_FLOAT(MC_ROLLRATE_D, 0.005),
    PARAM_FLOAT(MC_PITCHRATE_D, 0.005),
    PARAM_FLOAT(MC_YAWRATE_D, 0.002),
    PARAM_FLOAT(MC_ROLLRATE_FF, 0.03),
    PARAM_FLOAT(MC_PITCHRATE_FF, 0.03),
    PARAM_FLOAT(MC_YAWRATE_FF, 0.05),
    PARAM_FLOAT(MC_RATE_I_MIN, -0.2),
    PARAM_FLOAT(MC_RATE_I_MAX, 0.2),
    PARAM_FLOAT(MC_RATE_D_MIN, -0.2),
    PARAM_FLOAT(MC_RATE_D_MAX, 0.2),
    PARAM_FLOAT(MC_RATE_XY_LIM, PI / 2),
    PARAM_FLOAT(MC_RATE_Z_LIM, PI),
    PARAM_FLOAT(MC_OUT_MAX, 0.9),
    PARAM_FLOAT(MC_OUT_MIN, 0.1),
    PARAM_FLOAT(MC_HOVER_THRO, 0.5),
    PARAM_FLOAT(MC_RESPONSIVENESS, 0.5),
};
PARAM_GROUP_DEFINE(CONTROL, __param_list);

/* define log data */
static mlog_elem_t Control_Out_Elems[] = {
    MLOG_ELEMENT(timestamp, MLOG_UINT32),
    MLOG_ELEMENT_VEC(actuator_cmd, MLOG_UINT16, 16),
};
MLOG_BUS_DEFINE(Control_Out, Control_Out_Elems);

static McnNode_t fms_out_nod;
static McnNode_t ins_out_nod;

static int Control_Out_ID;
static mavlink_system_t mavlink_system;
static mavlink_message_t msg;

fmt_model_info_t control_model_info;

static int control_out_echo(void* param)
{
    Control_Out_Bus control_out;

    if (mcn_copy_from_hub((McnHub*)param, &control_out) != FMT_EOK)
        return -1;

    printf("timestamp:%d actuator:", control_out.timestamp);
    for (uint8_t i = 0; i < 16; i++) {
        if (control_out.actuator_cmd[i] > 0) {
            printf(" %d", control_out.actuator_cmd[i]);
        } else {
            break;
        }
    }
    printf("\n");
    return 0;
}

static void init_parameter(void)
{
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_XY_P), &CONTROL_PARAM.MC_VEL_XY_P));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_XY_I), &CONTROL_PARAM.MC_VEL_XY_I));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_XY_D), &CONTROL_PARAM.MC_VEL_XY_D));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_Z_P), &CONTROL_PARAM.MC_VEL_Z_P));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_Z_I), &CONTROL_PARAM.MC_VEL_Z_I));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_Z_D), &CONTROL_PARAM.MC_VEL_Z_D));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_XY_I_MIN), &CONTROL_PARAM.MC_VEL_XY_I_MIN));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_XY_I_MAX), &CONTROL_PARAM.MC_VEL_XY_I_MAX));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_XY_D_MIN), &CONTROL_PARAM.MC_VEL_XY_D_MIN));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_XY_D_MAX), &CONTROL_PARAM.MC_VEL_XY_D_MAX));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_Z_I_MIN), &CONTROL_PARAM.MC_VEL_Z_I_MIN));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_Z_I_MAX), &CONTROL_PARAM.MC_VEL_Z_I_MAX));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_Z_D_MIN), &CONTROL_PARAM.MC_VEL_Z_D_MIN));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_VEL_Z_D_MAX), &CONTROL_PARAM.MC_VEL_Z_D_MAX));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_ROLL_P), &CONTROL_PARAM.MC_ROLL_P));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_PITCH_P), &CONTROL_PARAM.MC_PITCH_P));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_ROLL_PITCH_LIM), &CONTROL_PARAM.MC_ROLL_PITCH_LIM));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_ROLLRATE_P), &CONTROL_PARAM.MC_ROLLRATE_P));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_PITCHRATE_P), &CONTROL_PARAM.MC_PITCHRATE_P));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_YAWRATE_P), &CONTROL_PARAM.MC_YAWRATE_P));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_ROLLRATE_I), &CONTROL_PARAM.MC_ROLLRATE_I));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_PITCHRATE_I), &CONTROL_PARAM.MC_PITCHRATE_I));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_YAWRATE_I), &CONTROL_PARAM.MC_YAWRATE_I));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_ROLLRATE_D), &CONTROL_PARAM.MC_ROLLRATE_D));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_PITCHRATE_D), &CONTROL_PARAM.MC_PITCHRATE_D));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_YAWRATE_D), &CONTROL_PARAM.MC_YAWRATE_D));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_ROLLRATE_FF), &CONTROL_PARAM.MC_ROLLRATE_FF));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_PITCHRATE_FF), &CONTROL_PARAM.MC_PITCHRATE_FF));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_YAWRATE_FF), &CONTROL_PARAM.MC_YAWRATE_FF));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_RATE_I_MIN), &CONTROL_PARAM.MC_RATE_I_MIN));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_RATE_I_MAX), &CONTROL_PARAM.MC_RATE_I_MAX));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_RATE_D_MIN), &CONTROL_PARAM.MC_RATE_D_MIN));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_RATE_D_MAX), &CONTROL_PARAM.MC_RATE_D_MAX));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_RATE_XY_LIM), &CONTROL_PARAM.MC_RATE_XY_LIM));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_RATE_Z_LIM), &CONTROL_PARAM.MC_RATE_Z_LIM));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_OUT_MAX), &CONTROL_PARAM.MC_OUT_MAX));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_OUT_MIN), &CONTROL_PARAM.MC_OUT_MIN));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_HOVER_THRO), &CONTROL_PARAM.MC_HOVER_THRO));
    FMT_CHECK(param_link_variable(PARAM_GET(CONTROL, MC_RESPONSIVENESS), &CONTROL_PARAM.MC_RESPONSIVENESS));
}

void control_interface_step(uint32_t timestamp)
{
    if (mcn_poll(fms_out_nod)) {
        mcn_copy(MCN_HUB(fms_output), fms_out_nod, &Controller_U.FMS_Out);
    }

    if (mcn_poll(ins_out_nod)) {
        mcn_copy(MCN_HUB(ins_output), ins_out_nod, &Controller_U.INS_Out);
    }

    Controller_step();

    mcn_publish(MCN_HUB(control_output), &Controller_Y.Control_Out);

    DEFINE_TIMETAG(control_output, 100);
    /* Log Control output bus data */
    if (check_timetag(TIMETAG(control_output))) {
        /* Log Control out data */
        mlog_push_msg((uint8_t*)&Controller_Y.Control_Out, Control_Out_ID, sizeof(Control_Out_Bus));

        /* send attitude command to gcs */
        Euler e = { .roll = att_cmd_B_rad[0], .pitch = att_cmd_B_rad[1], .yaw = 0 };
        quaternion q;
        mavlink_attitude_target_t att_target;

        quaternion_fromEuler(e, &q);

        att_target.time_boot_ms = systime_now_ms();
        att_target.type_mask = 64; /* ignore throttle */
        att_target.body_roll_rate = rate_cmd_B_radPs[0];
        att_target.body_pitch_rate = rate_cmd_B_radPs[1];
        att_target.body_yaw_rate = rate_cmd_B_radPs[2];
        att_target.q[0] = q.w;
        att_target.q[1] = q.x;
        att_target.q[2] = q.y;
        att_target.q[3] = q.z;

        mavlink_msg_attitude_target_encode(mavlink_system.sysid, mavlink_system.compid, &msg, &att_target);
        mavproxy_send_msg(MAVPROXY_GCS_CHAN, &msg, false);
    }
}

void control_interface_init(void)
{
    control_model_info.period = CONTROL_EXPORT.period;
    control_model_info.info = (char*)CONTROL_EXPORT.model_info;

    mcn_advertise(MCN_HUB(control_output), control_out_echo);

    fms_out_nod = mcn_subscribe(MCN_HUB(fms_output), NULL);
    ins_out_nod = mcn_subscribe(MCN_HUB(ins_output), NULL);

    Control_Out_ID = mlog_get_bus_id("Control_Out");
    FMT_ASSERT(Control_Out_ID >= 0);

    Controller_init();

    init_parameter();

    mavlink_system = mavproxy_get_system();
}