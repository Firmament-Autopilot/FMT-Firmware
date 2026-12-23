/******************************************************************************
 * Copyright 2020-2021 The Firmament Authors. All Rights Reserved.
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
#include <board_device.h>
#include <firmament.h>
#include <math.h>
#include <string.h>

#include "module/filter/butter.h"
#include "module/math/light_matrix.h"
#include "module/math/rotation.h"
#include "module/mavproxy/mavlink_status.h"
#include "module/sensor/sensor_airspeed.h"
#include "module/sensor/sensor_baro.h"
#include "module/sensor/sensor_gps.h"
#include "module/sensor/sensor_hub.h"
#include "module/sensor/sensor_imu.h"
#include "module/sensor/sensor_mag.h"
#include "module/sensor/sensor_select.h"
#include "module/workqueue/workqueue_manager.h"

#define MAX_IMU_DEV_NUM    2
#define MAX_MAG_DEV_NUM    2

/* a sensor without new data for this time is lost, a gps can be as slow as 1 Hz */
#define MAG_TIMEOUT_MS     500
#define BARO_TIMEOUT_MS    500
#define GPS_TIMEOUT_MS     2500
#define GPS_GOOD_HACC_M    5.0f
#define GPS_GOOD_NUM_SV    8
#define BARO_MIN_PA        10000.0f
#define BARO_MAX_PA        120000.0f
#define BARO_OFFSET_TAU_MS 2000

MCN_DEFINE(sensor_imu0_0, sizeof(imu_data_t));
MCN_DEFINE(sensor_imu0, sizeof(imu_data_t));

MCN_DEFINE(sensor_imu1_0, sizeof(imu_data_t));
MCN_DEFINE(sensor_imu1, sizeof(imu_data_t));

MCN_DEFINE(sensor_mag0_0, sizeof(mag_data_t));
MCN_DEFINE(sensor_mag0, sizeof(mag_data_t));

MCN_DEFINE(sensor_mag1_0, sizeof(mag_data_t));
MCN_DEFINE(sensor_mag1, sizeof(mag_data_t));

MCN_DEFINE(sensor_baro, sizeof(baro_data_t));

MCN_DEFINE(sensor_airspeed, sizeof(airspeed_data_t));

MCN_DEFINE(sensor_gps, sizeof(gps_data_t));

MCN_DEFINE(sensor_optflow, sizeof(optflow_data_t));

MCN_DEFINE(sensor_rangefinder, sizeof(rf_data_t));

static sensor_imu_t imu_dev[MAX_IMU_DEV_NUM] = { NULL };
static sensor_mag_t mag_dev[MAX_MAG_DEV_NUM] = { NULL };
static sensor_baro_t baro_dev[SENSOR_SOURCE_NUM] = { NULL };
static sensor_gps_t gps_dev[SENSOR_SOURCE_NUM] = { NULL };
static sensor_airspeed_t airspeed_dev = NULL;

/* primary / backup of the sensors the INS uses */
enum {
    SELECT_MAG = 0,
    SELECT_BARO,
    SELECT_GPS,
    SELECT_NUM
};

static const char* const select_name[SELECT_NUM] = { "Compass", "Baro", "GPS" };

static struct sensor_select selects[SELECT_NUM] = {
    { .timeout_ms = MAG_TIMEOUT_MS },
    { .timeout_ms = BARO_TIMEOUT_MS },
    { .timeout_ms = GPS_TIMEOUT_MS },
};

static Butter3* butter3_gyr[MAX_IMU_DEV_NUM][3];
static Butter3* butter3_acc[MAX_IMU_DEV_NUM][3];

static void dcm_from_euler(const float rpy[3], float dcm[9])
{
    float cosPhi = arm_cos_f32(rpy[0]);
    float sinPhi = arm_sin_f32(rpy[0]);
    float cosThe = arm_cos_f32(rpy[1]);
    float sinThe = arm_sin_f32(rpy[1]);
    float cosPsi = arm_cos_f32(rpy[2]);
    float sinPsi = arm_sin_f32(rpy[2]);

    dcm[0] = cosThe * cosPsi;
    dcm[1] = -cosPhi * sinPsi + sinPhi * sinThe * cosPsi;
    dcm[2] = sinPhi * sinPsi + cosPhi * sinThe * cosPsi;

    dcm[3] = cosThe * sinPsi;
    dcm[4] = cosPhi * cosPsi + sinPhi * sinThe * sinPsi;
    dcm[5] = -sinPhi * cosPsi + cosPhi * sinThe * sinPsi;

    dcm[6] = -sinThe;
    dcm[7] = sinPhi * cosThe;
    dcm[8] = cosPhi * cosThe;
}

static int echo_sensor_imu(void* param)
{
    fmt_err_t err;
    imu_data_t imu_report;

    err = mcn_copy_from_hub((McnHub*)param, &imu_report);

    if (err != FMT_EOK) {
        return -1;
    }

    console_printf("gyr:%f %f %f acc:%f %f %f\n",
                   imu_report.gyr_B_radDs[0],
                   imu_report.gyr_B_radDs[1],
                   imu_report.gyr_B_radDs[2],
                   imu_report.acc_B_mDs2[0],
                   imu_report.acc_B_mDs2[1],
                   imu_report.acc_B_mDs2[2]);

    return 0;
}

static int echo_sensor_mag(void* param)
{
    fmt_err_t err;
    mag_data_t mag_report;

    err = mcn_copy_from_hub((McnHub*)param, &mag_report);

    if (err != FMT_EOK) {
        return -1;
    }

    console_printf("mag:%f %f %f\n",
                   mag_report.mag_B_gauss[0],
                   mag_report.mag_B_gauss[1],
                   mag_report.mag_B_gauss[2]);

    return 0;
}

static int echo_sensor_baro(void* param)
{
    fmt_err_t err;
    baro_data_t baro_report;

    err = mcn_copy_from_hub((McnHub*)param, &baro_report);

    if (err != FMT_EOK) {
        return -1;
    }

    console_printf("timestamp:%lu pressure:%.2f temperature:%.2f altitude:%.2f\n",
                   (unsigned long)baro_report.timestamp_ms,
                   baro_report.pressure_pa,
                   baro_report.temperature_deg,
                   baro_report.altitude_m);

    return 0;
}

static int echo_sensor_airspeed(void* param)
{
    fmt_err_t err;
    airspeed_data_t airspeed_report;

    err = mcn_copy_from_hub((McnHub*)param, &airspeed_report);

    if (err != FMT_EOK) {
        return -1;
    }

    console_printf("timestamp:%lu diff_pressure:%f temperature:%f\n",
                   (unsigned long)airspeed_report.timestamp_ms,
                   airspeed_report.diff_pressure_pa,
                   airspeed_report.temperature_deg);

    return 0;
}

static int echo_sensor_gps(void* param)
{
    fmt_err_t err;
    gps_data_t gps_report;

    err = mcn_copy_from_hub((McnHub*)param, &gps_report);

    if (err != FMT_EOK) {
        return -1;
    }

    console_printf("lon:%ld lat:%ld alt:%ld fixType:%d numSV:%d hAcc:%.2f vAcc:%.2f sAcc:%.2f heading:%.2f hAcc:%.2f\n",
                   (long)gps_report.lon,
                   (long)gps_report.lat,
                   (long)gps_report.height,
                   gps_report.fixType,
                   gps_report.numSV,
                   gps_report.hAcc,
                   gps_report.vAcc,
                   gps_report.sAcc,
                   gps_report.heading,
                   gps_report.headingAcc);

    return 0;
}

static int echo_sensor_optflow(void* param)
{
    optflow_data_t optflow_report;

    if (mcn_copy_from_hub((McnHub*)param, &optflow_report) != FMT_EOK) {
        return -1;
    }

    console_printf("timestamp:%lu vx:%.2f vy:%.2f quality:%d\n",
                   (unsigned long)optflow_report.timestamp_ms,
                   optflow_report.vx_mPs,
                   optflow_report.vy_mPs,
                   optflow_report.quality);

    return 0;
}

static int echo_sensor_rangefinder(void* param)
{
    rf_data_t rf_report;

    if (mcn_copy_from_hub((McnHub*)param, &rf_report) != FMT_EOK) {
        return -1;
    }

    console_printf("timestamp:%lu distance:%.2f\n",
                   (unsigned long)rf_report.timestamp_ms,
                   rf_report.distance_m);

    return 0;
}

static void imu_rotation_init(uint8_t id)
{
    Mat level_rot;
    Mat gyr_rot;
    Mat acc_rot, acc_scale;
    float val_level_rot[9];
    float level_rpy[] = {
        PARAM_GET_FLOAT(CALIB, LEVEL_XOFF), PARAM_GET_FLOAT(CALIB, LEVEL_YOFF), PARAM_GET_FLOAT(CALIB, LEVEL_ZOFF)
    };

    /* Create Matrix */
    MatCreate(&gyr_rot, 3, 3);
    MatCreate(&acc_scale, 3, 3);
    MatCreate(&level_rot, 3, 3);
    MatCreate(&acc_rot, 3, 3);

    /* Get level calibration dcm */
    dcm_from_euler(level_rpy, val_level_rot);

    /* Init matrix value */
    MatSetVal(&level_rot, val_level_rot);
    MatSetVal(&gyr_rot, val_level_rot);

    if (id == 0) {
        float val_acc0_scale[] = {
            PARAM_GET_FLOAT(CALIB, ACC0_XXSCALE), PARAM_GET_FLOAT(CALIB, ACC0_XYSCALE), PARAM_GET_FLOAT(CALIB, ACC0_XZSCALE), PARAM_GET_FLOAT(CALIB, ACC0_XYSCALE), PARAM_GET_FLOAT(CALIB, ACC0_YYSCALE), PARAM_GET_FLOAT(CALIB, ACC0_YZSCALE), PARAM_GET_FLOAT(CALIB, ACC0_XZSCALE), PARAM_GET_FLOAT(CALIB, ACC0_YZSCALE), PARAM_GET_FLOAT(CALIB, ACC0_ZZSCALE)
        };
        /* calculate rotation matrix */
        MatSetVal(&acc_scale, val_acc0_scale);
        MatMul(&level_rot, &acc_scale, &acc_rot);
        /* set rotation */
        sensor_gyr_set_rotation(imu_dev[id], gyr_rot.buffer);
        sensor_acc_set_rotation(imu_dev[id], acc_rot.buffer);
    } else if (id == 1) {
        float val_acc1_scale[] = {
            PARAM_GET_FLOAT(CALIB, ACC1_XXSCALE), PARAM_GET_FLOAT(CALIB, ACC1_XYSCALE), PARAM_GET_FLOAT(CALIB, ACC1_XZSCALE), PARAM_GET_FLOAT(CALIB, ACC1_XYSCALE), PARAM_GET_FLOAT(CALIB, ACC1_YYSCALE), PARAM_GET_FLOAT(CALIB, ACC1_YZSCALE), PARAM_GET_FLOAT(CALIB, ACC1_XZSCALE), PARAM_GET_FLOAT(CALIB, ACC1_YZSCALE), PARAM_GET_FLOAT(CALIB, ACC1_ZZSCALE)
        };
        /* calculate rotation matrix */
        MatSetVal(&acc_scale, val_acc1_scale);
        MatMul(&level_rot, &acc_scale, &acc_rot);
        /* set rotation */
        sensor_gyr_set_rotation(imu_dev[id], gyr_rot.buffer);
        sensor_acc_set_rotation(imu_dev[id], acc_rot.buffer);
    } else {
        RT_ASSERT(false);
    }

    /* Delete matrix */
    MatDelete(&gyr_rot);
    MatDelete(&acc_rot);
    MatDelete(&acc_scale);
    MatDelete(&level_rot);
}

static void mag_rotation_init(uint8_t id)
{
    Mat level_rot;
    Mat mag_rot, mag_scale;
    float val_level_rot[9];
    float level_rpy[] = {
        PARAM_GET_FLOAT(CALIB, LEVEL_XOFF), PARAM_GET_FLOAT(CALIB, LEVEL_YOFF), PARAM_GET_FLOAT(CALIB, LEVEL_ZOFF)
    };

    /* Create Matrix */
    MatCreate(&mag_scale, 3, 3);
    MatCreate(&level_rot, 3, 3);
    MatCreate(&mag_rot, 3, 3);

    /* Get level calibration dcm */
    dcm_from_euler(level_rpy, val_level_rot);

    /* Init matrix value */
    MatSetVal(&level_rot, val_level_rot);

    if (id == 0) {
        float val_mag0_scale[] = {
            PARAM_GET_FLOAT(CALIB, MAG0_XXSCALE), PARAM_GET_FLOAT(CALIB, MAG0_XYSCALE), PARAM_GET_FLOAT(CALIB, MAG0_XZSCALE), PARAM_GET_FLOAT(CALIB, MAG0_XYSCALE), PARAM_GET_FLOAT(CALIB, MAG0_YYSCALE), PARAM_GET_FLOAT(CALIB, MAG0_YZSCALE), PARAM_GET_FLOAT(CALIB, MAG0_XZSCALE), PARAM_GET_FLOAT(CALIB, MAG0_YZSCALE), PARAM_GET_FLOAT(CALIB, MAG0_ZZSCALE)
        };
        /* Calculate rotation matrix */
        MatSetVal(&mag_scale, val_mag0_scale);
        MatMul(&level_rot, &mag_scale, &mag_rot);
        /* Set rotation */
        sensor_mag_set_rotation(mag_dev[id], mag_rot.buffer);
    } else if (id == 1) {
        float val_mag1_scale[] = {
            PARAM_GET_FLOAT(CALIB, MAG1_XXSCALE), PARAM_GET_FLOAT(CALIB, MAG1_XYSCALE), PARAM_GET_FLOAT(CALIB, MAG1_XZSCALE), PARAM_GET_FLOAT(CALIB, MAG1_XYSCALE), PARAM_GET_FLOAT(CALIB, MAG1_YYSCALE), PARAM_GET_FLOAT(CALIB, MAG1_YZSCALE), PARAM_GET_FLOAT(CALIB, MAG1_XZSCALE), PARAM_GET_FLOAT(CALIB, MAG1_YZSCALE), PARAM_GET_FLOAT(CALIB, MAG1_ZZSCALE)
        };
        /* Calculate rotation matrix */
        MatSetVal(&mag_scale, val_mag1_scale);
        MatMul(&level_rot, &mag_scale, &mag_rot);
        /* Set rotation */
        sensor_mag_set_rotation(mag_dev[id], mag_rot.buffer);
    } else {
        RT_ASSERT(false);
    }

    /* Delete matrix */
    MatDelete(&mag_rot);
    MatDelete(&mag_scale);
    MatDelete(&level_rot);
}

static void imu_offset_init(uint8_t id)
{
    if (id == 0) {
        float gyr0_offset[] = {
            PARAM_GET_FLOAT(CALIB, GYRO0_XOFF), PARAM_GET_FLOAT(CALIB, GYRO0_YOFF), PARAM_GET_FLOAT(CALIB, GYRO0_ZOFF)
        };
        float acc0_offset[] = {
            PARAM_GET_FLOAT(CALIB, ACC0_XOFF), PARAM_GET_FLOAT(CALIB, ACC0_YOFF), PARAM_GET_FLOAT(CALIB, ACC0_ZOFF)
        };
        /* Set offset */
        sensor_gyr_set_offset(imu_dev[id], gyr0_offset);
        sensor_acc_set_offset(imu_dev[id], acc0_offset);
    } else if (id == 1) {
        float gyr1_offset[] = {
            PARAM_GET_FLOAT(CALIB, GYRO1_XOFF), PARAM_GET_FLOAT(CALIB, GYRO1_YOFF), PARAM_GET_FLOAT(CALIB, GYRO1_ZOFF)
        };
        float acc1_offset[] = {
            PARAM_GET_FLOAT(CALIB, ACC1_XOFF), PARAM_GET_FLOAT(CALIB, ACC1_YOFF), PARAM_GET_FLOAT(CALIB, ACC1_ZOFF)
        };
        /* Set offset */
        sensor_gyr_set_offset(imu_dev[id], gyr1_offset);
        sensor_acc_set_offset(imu_dev[id], acc1_offset);
    } else {
        RT_ASSERT(false);
    }
}

static void mag_offset_init(uint8_t id)
{
    if (id == 0) {
        float mag0_offset[] = {
            PARAM_GET_FLOAT(CALIB, MAG0_XOFF), PARAM_GET_FLOAT(CALIB, MAG0_YOFF), PARAM_GET_FLOAT(CALIB, MAG0_ZOFF)
        };
        /* Set offset */
        sensor_mag_set_offset(mag_dev[id], mag0_offset);
    } else if (id == 1) {
        float mag1_offset[] = {
            PARAM_GET_FLOAT(CALIB, MAG1_XOFF), PARAM_GET_FLOAT(CALIB, MAG1_YOFF), PARAM_GET_FLOAT(CALIB, MAG1_ZOFF)
        };
        /* Set offset */
        sensor_mag_set_offset(mag_dev[id], mag1_offset);
    } else {
        RT_ASSERT(false);
    }
}

static void imu_filter_init(uint8_t id)
{
    RT_ASSERT(id < MAX_IMU_DEV_NUM);

    /* 30Hz cut-off frequency, 1000Hz sampling frequency */
    float B30[4] = { 0.00069934964990098214, 0.0020980489497029464, 0.0020980489497029464, 0.00069934964990098214 };
    float A30[4] = { 1.0, -2.6235518066052381, 2.31468258108911, -0.685535977284664 };

    // /* 25Hz cut-off frequency, 1000Hz sampling frequency */
    // float B25[4] = { 0.00041654613907576854, 0.0012496384172273056, 0.0012496384172273056, 0.00041654613907576854 };
    // float A25[4] = { 1.0, -2.6861573965481433, 2.4196551109664726, -0.730165345305723 };

    // /* 20Hz cut-off frequency, 1000Hz sampling frequency */
    // float B20[4] = { 0.0002196062112253816, 0.00065881863367614479, 0.00065881863367614479, 0.0002196062112253816 };
    // float A20[4] = { 1.0, -2.7488358092146759, 2.5282312191425591, -0.7776385602380802 };

    butter3_gyr[id][0] = butter3_filter_create(B30, A30);
    butter3_gyr[id][1] = butter3_filter_create(B30, A30);
    butter3_gyr[id][2] = butter3_filter_create(B30, A30);
    RT_ASSERT(butter3_gyr[id][0] != NULL);
    RT_ASSERT(butter3_gyr[id][1] != NULL);
    RT_ASSERT(butter3_gyr[id][2] != NULL);

    butter3_acc[id][0] = butter3_filter_create(B30, A30);
    butter3_acc[id][1] = butter3_filter_create(B30, A30);
    butter3_acc[id][2] = butter3_filter_create(B30, A30);
    RT_ASSERT(butter3_acc[id][0] != NULL);
    RT_ASSERT(butter3_acc[id][1] != NULL);
    RT_ASSERT(butter3_acc[id][2] != NULL);
}

static void mag_filter_init(uint8_t id)
{
    /* do nothing */
}

fmt_err_t sensor_update_calibration(void)
{
    for (uint8_t id = 0; id < MAX_IMU_DEV_NUM; id++) {
        if (imu_dev[id] != NULL) {
            imu_rotation_init(id);
            imu_offset_init(id);
        }
    }

    for (uint8_t id = 0; id < MAX_MAG_DEV_NUM; id++) {
        if (mag_dev[id] != NULL) {
            mag_rotation_init(id);
            mag_offset_init(id);
        }
    }

    return FMT_EOK;
}

/**
 * @brief Advertise sensor imu topic
 *
 * @param id sensor id
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t advertise_sensor_imu(uint8_t id)
{
    switch (id) {
    case 0:
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_imu0_0), echo_sensor_imu));
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_imu0), echo_sensor_imu));
        break;
    case 1:
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_imu1_0), echo_sensor_imu));
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_imu1), echo_sensor_imu));
        break;
    default:
        return FMT_EINVAL;
    }

    return FMT_EOK;
}

/**
 * @brief Advertise sensor mag topic
 *
 * @param id sensor id
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t advertise_sensor_mag(uint8_t id)
{
    switch (id) {
    case 0:
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_mag0_0), echo_sensor_mag));
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_mag0), echo_sensor_mag));
        break;
    case 1:
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_mag1_0), echo_sensor_mag));
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_mag1), echo_sensor_mag));
        break;
    default:
        return FMT_EINVAL;
    }

    return FMT_EOK;
}

/**
 * @brief Advertise sensor barometer topic
 *
 * @param id sensor topic
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t advertise_sensor_baro(uint8_t id)
{
    switch (id) {
    case 0:
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_baro), echo_sensor_baro));
        break;
    default:
        return FMT_EINVAL;
    }

    return FMT_EOK;
}

/**
 * @brief Advertise sensor airspeed topic
 *
 * @param id sensor topic
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t advertise_sensor_airspeed(uint8_t id)
{
    switch (id) {
    case 0:
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_airspeed), echo_sensor_airspeed));
        break;
    default:
        return FMT_EINVAL;
    }

    return FMT_EOK;
}

/**
 * @brief Advertise sensor gps topic
 *
 * @param id sensor topic
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t advertise_sensor_gps(uint8_t id)
{
    switch (id) {
    case 0:
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_gps), echo_sensor_gps));
        break;
    default:
        return FMT_EINVAL;
    }

    return FMT_EOK;
}

/**
 * @brief Advertise sensor optical flow topic
 *
 * @param id sensor topic
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t advertise_sensor_optflow(uint8_t id)
{
    switch (id) {
    case 0:
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_optflow), echo_sensor_optflow));
        break;
    default:
        return FMT_EINVAL;
    }

    return FMT_EOK;
}

/**
 * @brief Advertise sensor range finder topic
 *
 * @param id sensor topic
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t advertise_sensor_rangefinder(uint8_t id)
{
    switch (id) {
    case 0:
        FMT_TRY(mcn_advertise(MCN_HUB(sensor_rangefinder), echo_sensor_rangefinder));
        break;
    default:
        return FMT_EINVAL;
    }

    return FMT_EOK;
}

/**
 * @brief Register imu sensor
 *
 * @param gyr_dev_name Gyroscope device name
 * @param acc_dev_name Accelerometer device name
 * @param id Sensor id to be registered, start from 0
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t register_sensor_imu(const char* gyr_dev_name, const char* acc_dev_name, uint8_t id)
{
    RT_ASSERT(id < MAX_IMU_DEV_NUM);

    imu_dev[id] = sensor_imu_init(gyr_dev_name, acc_dev_name);
    if (imu_dev[id] == NULL) {
        return FMT_ERROR;
    }

    /* Initialize imu rotation matrix */
    imu_rotation_init(id);
    /* Initialize imu offset */
    imu_offset_init(id);
    /* Initialize imu filter */
    imu_filter_init(id);

    return advertise_sensor_imu(id);
}

/**
 * @brief Register magnetometer sensor
 *
 * @param dev_name Magnetometer device name
 * @param id Sensor id to be registered, start from 0
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t register_sensor_mag(const char* dev_name, uint8_t id)
{
    RT_ASSERT(id < MAX_MAG_DEV_NUM);

    mag_dev[id] = sensor_mag_init(dev_name);
    if (mag_dev[id] == NULL) {
        return FMT_ERROR;
    }

    /* Initialize mag rotation matrix */
    mag_rotation_init(id);
    /* Initialize mag offset */
    mag_offset_init(id);
    /* Initialize mag filter */
    mag_filter_init(id);

    return advertise_sensor_mag(id);
}

/**
 * @brief Register barometer sensor
 *
 * @param dev_name Barometer device name
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t register_sensor_barometer(const char* dev_name)
{
    baro_dev[SENSOR_PRIMARY] = sensor_baro_init(dev_name);
    if (baro_dev[SENSOR_PRIMARY] == NULL) {
        return FMT_ERROR;
    }

    return advertise_sensor_baro(0);
}

/**
 * @brief Register the barometer that is used when the first one is lost
 *
 * @param dev_name Barometer device name
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t register_sensor_barometer_backup(const char* dev_name)
{
    baro_dev[SENSOR_BACKUP] = sensor_baro_init(dev_name);

    return baro_dev[SENSOR_BACKUP] != NULL ? FMT_EOK : FMT_ERROR;
}

/**
 * @brief Register gps sensor. If there is a gps already, this one is the backup
 * @note The drivers of the serial gps call it after they configured the gps,
 *       so a bsp can register another gps first to give it the priority
 *
 * @param dev_name GPS device name
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t register_sensor_gps(const char* dev_name)
{
    fmt_err_t err;

    if (gps_dev[SENSOR_PRIMARY] != NULL) {
        return register_sensor_gps_backup(dev_name);
    }

    gps_dev[SENSOR_PRIMARY] = sensor_gps_init(dev_name);
    if (gps_dev[SENSOR_PRIMARY] == NULL) {
        return FMT_ERROR;
    }

    err = advertise_sensor_gps(0);

    return err == FMT_ENOTHANDLE ? FMT_EOK : err;
}

/**
 * @brief Register the gps that is used when the first one is lost or has no fix
 *
 * @param dev_name GPS device name
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t register_sensor_gps_backup(const char* dev_name)
{
    fmt_err_t err;

    gps_dev[SENSOR_BACKUP] = sensor_gps_init(dev_name);
    if (gps_dev[SENSOR_BACKUP] == NULL) {
        return FMT_ERROR;
    }

    /* the first gps can come later or never */
    err = advertise_sensor_gps(0);

    return err == FMT_ENOTHANDLE ? FMT_EOK : err;
}

fmt_err_t register_sensor_optflow(const char* dev_name)
{
    // TODO
    FMT_TRY(mcn_advertise(MCN_HUB(sensor_optflow), NULL));
    return FMT_EOK;
}

fmt_err_t register_sensor_rangefinder(const char* dev_name)
{
    // TODO
    FMT_TRY(mcn_advertise(MCN_HUB(sensor_rangefinder), NULL));
    return FMT_EOK;
}

/**
 * @brief Register airspeed sensor
 *
 * @param dev_name Airspeed device name
 * @return fmt_err_t FMT_EOK for success
 */
fmt_err_t register_sensor_airspeed(const char* dev_name)
{
    airspeed_dev = sensor_airspeed_init(dev_name);
    if (airspeed_dev == NULL) {
        return FMT_ERROR;
    }

    return advertise_sensor_airspeed(0);
}

/**
 * @brief Collect sensor data
 * @note Should be invoked periodically. e.g, at 1KHz
 */
void sensor_collect_high_freq(void)
{
    float temp[3];
    enum Rotation board_rot = PARAM_GET_UINT8(CALIB, SENS_BOARD_ROT);

    /*
     * Collect imu data
     */
    imu_data_t imu_data;
    DEFINE_TIMETAG(imu_interval, 1);

    if (check_timetag(TIMETAG(imu_interval))) {
        imu_data.timestamp_ms = systime_now_ms();

        /* Collect imu0 data */
        if (imu_dev[0] != NULL) {
            if (sensor_gyr_measure(imu_dev[0], imu_data.gyr_B_radDs) == FMT_EOK
                && sensor_acc_measure(imu_dev[0], imu_data.acc_B_mDs2) == FMT_EOK) {
                /* do board rotation */
                rotation(board_rot, &imu_data.gyr_B_radDs[0], &imu_data.gyr_B_radDs[1], &imu_data.gyr_B_radDs[2]);
                rotation(board_rot, &imu_data.acc_B_mDs2[0], &imu_data.acc_B_mDs2[1], &imu_data.acc_B_mDs2[2]);
                /* publish scaled imu data without calibration and filtering */
                mcn_publish(MCN_HUB(sensor_imu0_0), &imu_data);
                /* do calibration */
                sensor_gyr_correct(imu_dev[0], imu_data.gyr_B_radDs, temp);
                imu_data.gyr_B_radDs[0] = temp[0];
                imu_data.gyr_B_radDs[1] = temp[1];
                imu_data.gyr_B_radDs[2] = temp[2];
                sensor_acc_correct(imu_dev[0], imu_data.acc_B_mDs2, temp);
                imu_data.acc_B_mDs2[0] = temp[0];
                imu_data.acc_B_mDs2[1] = temp[1];
                imu_data.acc_B_mDs2[2] = temp[2];
                /* do filtering */
                imu_data.gyr_B_radDs[0] = butter3_filter_process(imu_data.gyr_B_radDs[0], butter3_gyr[0][0]);
                imu_data.gyr_B_radDs[1] = butter3_filter_process(imu_data.gyr_B_radDs[1], butter3_gyr[0][1]);
                imu_data.gyr_B_radDs[2] = butter3_filter_process(imu_data.gyr_B_radDs[2], butter3_gyr[0][2]);
                imu_data.acc_B_mDs2[0] = butter3_filter_process(imu_data.acc_B_mDs2[0], butter3_acc[0][0]);
                imu_data.acc_B_mDs2[1] = butter3_filter_process(imu_data.acc_B_mDs2[1], butter3_acc[0][1]);
                imu_data.acc_B_mDs2[2] = butter3_filter_process(imu_data.acc_B_mDs2[2], butter3_acc[0][2]);
                /* publish calibrated & filtered imu data */
                mcn_publish(MCN_HUB(sensor_imu0), &imu_data);
            }
        }

        /* Collect imu1 data */
        if (imu_dev[1] != NULL) {
            if (sensor_gyr_measure(imu_dev[1], imu_data.gyr_B_radDs) == FMT_EOK
                && sensor_acc_measure(imu_dev[1], imu_data.acc_B_mDs2) == FMT_EOK) {
                /* do board rotation */
                rotation(board_rot, &imu_data.gyr_B_radDs[0], &imu_data.gyr_B_radDs[1], &imu_data.gyr_B_radDs[2]);
                rotation(board_rot, &imu_data.acc_B_mDs2[0], &imu_data.acc_B_mDs2[1], &imu_data.acc_B_mDs2[2]);
                /* publish scaled imu data without calibration and filtering */
                mcn_publish(MCN_HUB(sensor_imu1_0), &imu_data);
                /* do calibration */
                sensor_gyr_correct(imu_dev[1], imu_data.gyr_B_radDs, temp);
                imu_data.gyr_B_radDs[0] = temp[0];
                imu_data.gyr_B_radDs[1] = temp[1];
                imu_data.gyr_B_radDs[2] = temp[2];
                sensor_acc_correct(imu_dev[1], imu_data.acc_B_mDs2, temp);
                imu_data.acc_B_mDs2[0] = temp[0];
                imu_data.acc_B_mDs2[1] = temp[1];
                imu_data.acc_B_mDs2[2] = temp[2];
                /* do filtering */
                imu_data.gyr_B_radDs[0] = butter3_filter_process(imu_data.gyr_B_radDs[0], butter3_gyr[1][0]);
                imu_data.gyr_B_radDs[1] = butter3_filter_process(imu_data.gyr_B_radDs[1], butter3_gyr[1][1]);
                imu_data.gyr_B_radDs[2] = butter3_filter_process(imu_data.gyr_B_radDs[2], butter3_gyr[1][2]);
                imu_data.acc_B_mDs2[0] = butter3_filter_process(imu_data.acc_B_mDs2[0], butter3_acc[1][0]);
                imu_data.acc_B_mDs2[1] = butter3_filter_process(imu_data.acc_B_mDs2[1], butter3_acc[1][1]);
                imu_data.acc_B_mDs2[2] = butter3_filter_process(imu_data.acc_B_mDs2[2], butter3_acc[1][2]);
                /* publish calibrated & filtered imu data */
                mcn_publish(MCN_HUB(sensor_imu1), &imu_data);
            }
        }
    }
}

/* tell the ground station which source is used, in the work queue because the
 * message can wait for the serial port */
static void notify_work(void* parameter)
{
    static uint8_t notified[SELECT_NUM];

    for (uint8_t i = 0; i < SELECT_NUM; i++) {
        uint8_t used = selects[i].used;

        if (used != notified[i]) {
            notified[i] = used;
            mavlink_send_statustext(used == SENSOR_BACKUP ? MAVLINK_STATUS_WARNING : MAVLINK_STATUS_INFO,
                                    "%s: %s used",
                                    select_name[i],
                                    used == SENSOR_BACKUP ? "primary lost, backup" : "primary");
        }
    }
}

static struct WorkItem notify_item = {
    .name = "sens_sel",
    .period = 0,
    .schedule_time = 0,
    .run = notify_work
};

static void update_select(uint8_t id, bool backup_usable, uint32_t now)
{
    if (sensor_select_update(&selects[id], backup_usable, now)) {
        WorkQueue_t wq = workqueue_find("wq:lp_work");

        if (wq != NULL) {
            workqueue_schedule_work(wq, &notify_item);
        }
    }
}

/* a wrong heading is worse than none, so an uncalibrated compass is no backup */
static bool mag_backup_usable(void)
{
    const sensor_mag_t mag = mag_dev[SENSOR_BACKUP];

    return mag != NULL && (mag->offset[0] != 0.0f || mag->offset[1] != 0.0f || mag->offset[2] != 0.0f);
}

static void collect_mag(void)
{
    static float last_raw[MAX_MAG_DEV_NUM][3];
    enum Rotation board_rot = PARAM_GET_UINT8(CALIB, SENS_BOARD_ROT);
    enum Rotation ext_rot[MAX_MAG_DEV_NUM] = { PARAM_GET_UINT8(CALIB, CAL_MAG0_ROT), PARAM_GET_UINT8(CALIB, CAL_MAG1_ROT) };
    mag_data_t mag_data[MAX_MAG_DEV_NUM];
    bool updated[MAX_MAG_DEV_NUM] = { false };
    uint32_t now = systime_now_ms();
    uint8_t used;

    for (uint8_t id = 0; id < MAX_MAG_DEV_NUM; id++) {
        mag_data_t* data = &mag_data[id];
        float raw[3];

        if (mag_dev[id] == NULL || sensor_mag_measure(mag_dev[id], raw) != FMT_EOK) {
            continue;
        }
        /* there is always noise, a sensor that repeats its value is stuck */
        if (memcmp(raw, last_raw[id], sizeof(raw)) != 0) {
            memcpy(last_raw[id], raw, sizeof(raw));
            sensor_select_report(&selects[SELECT_MAG], id, SENSOR_LEVEL_GOOD, now);
        }

        /* do external mag rotation or board rotation */
        rotation(IS_EXTERNAL_DEV(mag_dev[id]->dev) ? ext_rot[id] : board_rot, &raw[0], &raw[1], &raw[2]);

        data->timestamp_ms = now;
        memcpy(data->mag_B_gauss, raw, sizeof(raw));
        /* publish scaled mag data without calibration and filtering */
        mcn_publish(id == 0 ? MCN_HUB(sensor_mag0_0) : MCN_HUB(sensor_mag1_0), data);
        /* do calibration */
        sensor_mag_correct(mag_dev[id], raw, data->mag_B_gauss);
        updated[id] = true;
    }

    if (updated[1]) {
        mcn_publish(MCN_HUB(sensor_mag1), &mag_data[1]);
    }

    /* the calibrated mag0 is the compass in use */
    update_select(SELECT_MAG, mag_backup_usable(), now);
    used = selects[SELECT_MAG].used;
    if (updated[used]) {
        mcn_publish(MCN_HUB(sensor_mag0), &mag_data[used]);
    }
}

static void collect_baro(void)
{
    static float last_pa[SENSOR_SOURCE_NUM];
    static float offset_pa; /* primary - backup */
    static bool offset_valid;
    static uint32_t offset_ms;
    struct sensor_select* sel = &selects[SELECT_BARO];
    baro_data_t baro_data[SENSOR_SOURCE_NUM];
    bool updated[SENSOR_SOURCE_NUM] = { false };
    uint32_t now = systime_now_ms();

    for (uint8_t i = 0; i < SENSOR_SOURCE_NUM; i++) {
        if (baro_dev[i] == NULL || !sensor_baro_check_ready(baro_dev[i])
            || sensor_baro_read(baro_dev[i], &baro_data[i]) != FMT_EOK) {
            continue;
        }
        updated[i] = true;
        /* there is always noise, a sensor that repeats its value is stuck */
        if (baro_data[i].pressure_pa != last_pa[i] && baro_data[i].pressure_pa > BARO_MIN_PA && baro_data[i].pressure_pa < BARO_MAX_PA) {
            last_pa[i] = baro_data[i].pressure_pa;
            sensor_select_report(sel, i, SENSOR_LEVEL_GOOD, now);
        }
    }

    update_select(SELECT_BARO, true, now);

    /* Two baros differ by some 10 Pa (meters). Learn the difference while both
     * work, so the height does not jump when the backup takes over. While the
     * backup is used the filter also moves it to the primary that came back,
     * before the primary is used again. */
    if (updated[SENSOR_BACKUP] && sensor_select_level(sel, SENSOR_PRIMARY, now) == SENSOR_LEVEL_GOOD
        && sensor_select_level(sel, SENSOR_BACKUP, now) == SENSOR_LEVEL_GOOD) {
        float diff = last_pa[SENSOR_PRIMARY] - last_pa[SENSOR_BACKUP];

        if (!offset_valid && sel->used == SENSOR_PRIMARY) {
            offset_pa = diff;
        } else {
            uint32_t dt = now - offset_ms;

            dt = dt > 100 ? 100 : dt;
            offset_pa += (diff - offset_pa) * (float)dt / (float)(BARO_OFFSET_TAU_MS + dt);
        }
        offset_valid = true;
        offset_ms = now;
    }

    if (updated[sel->used]) {
        baro_data_t* data = &baro_data[sel->used];

        if (sel->used == SENSOR_BACKUP) {
            data->pressure_pa += offset_pa;
            /* as the baro drivers */
            data->altitude_m = 44330.0f * (1.0f - powf(data->pressure_pa / 101325.0f, 1.0f / 5.255f));
        }
        /* publish barometer data */
        mcn_publish(MCN_HUB(sensor_baro), data);
    }
}

static void collect_gps(void)
{
    struct sensor_select* sel = &selects[SELECT_GPS];
    gps_data_t gps_data[SENSOR_SOURCE_NUM];
    bool updated[SENSOR_SOURCE_NUM] = { false };
    uint32_t now = systime_now_ms();

    for (uint8_t i = 0; i < SENSOR_SOURCE_NUM; i++) {
        if (gps_dev[i] == NULL || !sensor_gps_check_ready(gps_dev[i]) || sensor_gps_read(gps_dev[i], &gps_data[i]) != FMT_EOK) {
            continue;
        }
        updated[i] = true;
        /* the INS takes a gps with the same condition */
        bool good = gps_data[i].fixType >= 3 && gps_data[i].hAcc < GPS_GOOD_HACC_M && gps_data[i].numSV >= GPS_GOOD_NUM_SV;

        sensor_select_report(sel, i, good ? SENSOR_LEVEL_GOOD : SENSOR_LEVEL_ALIVE, now);
    }

    update_select(SELECT_GPS, gps_dev[SENSOR_BACKUP] != NULL, now);

    if (updated[sel->used]) {
        /* publish gps data */
        mcn_publish(MCN_HUB(sensor_gps), &gps_data[sel->used]);
    }
}

void sensor_collect_low_freq(void)
{
    /*
     * Collect magnetometer data
     */
    DEFINE_TIMETAG(mag_interval, 10);

    if (check_timetag(TIMETAG(mag_interval))) {
        collect_mag();
    }

    /*
     * Collect barometer data
     */
    collect_baro();

    /*
     * Collect gps data
     */
    collect_gps();

    /*
     * Collect airspeed data
     */
    airspeed_data_t airspeed_data;
    DEFINE_TIMETAG(airspeed_interval, 20);

    if (check_timetag(TIMETAG(airspeed_interval))) {
        if (airspeed_dev != NULL) {
            if (sensor_airspeed_measure(airspeed_dev, &airspeed_data) == FMT_EOK) {
                /* publish airspeed data */
                mcn_publish(MCN_HUB(sensor_airspeed), &airspeed_data);
            }
        }
    }
}

void sensor_collect_all(void)
{
    sensor_collect_high_freq();
    sensor_collect_low_freq();
}

/* shell command: the sources of each sensor and which one is used */
static int cmd_sensor(int argc, char** argv)
{
    static const char* const level_name[] = { "lost", "no fix", "good" };
    uint32_t now = systime_now_ms();

    printf("sensor   priority  device      state           used\n");
    for (uint8_t i = 0; i < SELECT_NUM; i++) {
        for (uint8_t src = 0; src < SENSOR_SOURCE_NUM; src++) {
            rt_device_t dev = NULL;
            const char* state = level_name[sensor_select_level(&selects[i], src, now)];

            if (i == SELECT_MAG && mag_dev[src] != NULL) {
                dev = mag_dev[src]->dev;
            } else if (i == SELECT_BARO && baro_dev[src] != NULL) {
                dev = baro_dev[src]->dev;
            } else if (i == SELECT_GPS && gps_dev[src] != NULL) {
                dev = gps_dev[src]->dev;
            }
            if (dev == NULL) {
                continue;
            }
            if (i == SELECT_MAG && src == SENSOR_BACKUP && !mag_backup_usable()) {
                state = "not calibrated";
            }
            printf("%-8s %-9s %-11s %-15s %s\n",
                   select_name[i],
                   src == SENSOR_PRIMARY ? "primary" : "backup",
                   dev->parent.name,
                   state,
                   selects[i].used == src ? "*" : "");
        }
    }

    return 0;
}
FINSH_FUNCTION_EXPORT_ALIAS(cmd_sensor, __cmd_sensor, primary and backup sensors);
