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
#include <firmament.h>

#include <msh.h>
#include <shell.h>
#include <string.h>

#include "board.h"
#include "board_device.h"
#include "bsp_header.h"
#include "default_config.h"
#include "drv_act.h"
#include "drv_adc.h"
#include "drv_eth.h"
#include "drv_fdcan.h"
#include "drv_gpio.h"
#include "drv_heater.h"
#include "drv_i2c.h"
#include "drv_rc.h"
#include "drv_rtc.h"
#include "drv_sdio.h"
#include "drv_spi.h"
#include "drv_systick.h"
#include "drv_usart.h"
#include "drv_usbd_cdc.h"
#include "led.h"

#include "driver/actuator/esc_dronecan.h"
#include "driver/airspeed/ms4525.h"
#include "driver/barometer/baro_dronecan.h"
#include "driver/barometer/spl06.h"
#include "driver/gps/gps_dronecan.h"
#include "driver/imu/bmi088.h"
#include "driver/imu/icm42688p.h"
#include "driver/mag/bmm150.h"
#include "driver/mag/mag_dronecan.h"
#include "driver/mag/qmc5883l.h"
#include "driver/mtd/gd25qxx.h"
#include "driver/range_finder/tofsense.h"
#include "driver/vision_flow/mtf_01.h"
#include "module/config/dronecan_config.h"
#include "module/dronecan/dronecan.h"
#include "module/dronecan/dronecan_dna.h"
#include "module/file_manager/file_manager.h"
#include "module/mavproxy/mavproxy.h"
#include "module/param/param.h"
#include "module/pmu/power_manager.h"
#include "module/sensor/sensor_gps.h"
#include "module/sensor/sensor_hub.h"
#include "module/sysio/actuator_cmd.h"
#include "module/sysio/auto_cmd.h"
#include "module/sysio/gcs_cmd.h"
#include "module/sysio/mission_data.h"
#include "module/sysio/pilot_cmd.h"
#include "module/task_manager/task_manager.h"
#include "module/utils/devmq.h"
#include "module/workqueue/workqueue_manager.h"

#ifdef FMT_USING_UNIT_TEST
    #include "utest.h"
#endif

#define SYS_CONFIG_FILE "/sys/sysconfig.toml"
#define SYS_INIT_SCRIPT "/sys/init.sh"

static const struct dfs_mount_tbl mnt_table[] = {
    { "sd0", "/", "elm", 0, NULL },
    { "mtdblk0", "/mnt/mtdblk0", "elm", 0, NULL },
    { NULL } /* NULL indicate the end */
};

bool get_device_uid(uint32_t uid[3])
{
    uid[0] = LL_GetUID_Word0();
    uid[1] = LL_GetUID_Word1();
    uid[2] = LL_GetUID_Word2();

    return true;
}

static void MPU_Config(void)
{
    MPU_Region_InitTypeDef MPU_InitStruct = { 0 };

    /* Disable the MPU before configure */
    HAL_MPU_Disable();

    /* Configure the MPU attributes as WT for AXI SRAM */
    MPU_InitStruct.Enable = MPU_REGION_ENABLE;
    MPU_InitStruct.BaseAddress = 0x24000000;
    MPU_InitStruct.Size = MPU_REGION_SIZE_512KB;
    MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
    MPU_InitStruct.IsBufferable = MPU_ACCESS_BUFFERABLE;
    MPU_InitStruct.IsCacheable = MPU_ACCESS_CACHEABLE;
    MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
    MPU_InitStruct.Number = MPU_REGION_NUMBER0;
    MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL1;
    MPU_InitStruct.SubRegionDisable = 0x00;
    MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
    HAL_MPU_ConfigRegion(&MPU_InitStruct);

    /* Configure the MPU attributes as Device not cacheable
       for ETH DMA descriptors */
    MPU_InitStruct.Enable = MPU_REGION_ENABLE;
    MPU_InitStruct.BaseAddress = 0x30040000;
    MPU_InitStruct.Size = MPU_REGION_SIZE_256B;
    MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
    MPU_InitStruct.IsBufferable = MPU_ACCESS_BUFFERABLE;
    MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
    MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
    MPU_InitStruct.Number = MPU_REGION_NUMBER2;
    MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
    MPU_InitStruct.SubRegionDisable = 0x00;
    MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_ENABLE;

    HAL_MPU_ConfigRegion(&MPU_InitStruct);

    /* Configure the MPU attributes as Cacheable write through
       for LwIP RAM heap which contains the Tx buffers */
    MPU_InitStruct.Enable = MPU_REGION_ENABLE;
    MPU_InitStruct.BaseAddress = 0x30044000;
    MPU_InitStruct.Size = MPU_REGION_SIZE_16KB;
    MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
    MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;
    MPU_InitStruct.IsCacheable = MPU_ACCESS_CACHEABLE;
    MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
    MPU_InitStruct.Number = MPU_REGION_NUMBER3;
    MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
    MPU_InitStruct.SubRegionDisable = 0x00;
    MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_ENABLE;

    HAL_MPU_ConfigRegion(&MPU_InitStruct);

    /* Enable the MPU */
    HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);
}

/**
 * @brief  CPU Config.
 * @param  None
 * @retval None
 */
static void CPU_Config(void)
{
    /* Allow interrupts of all priorities to be responded to */
    __set_BASEPRI(0);
    /* Config MPU */
    MPU_Config();
    /* Enable I-Cache */
    SCB_EnableICache();
    /* Enable D-Cache */
    // SCB_EnableDCache();
}

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
    console_printf("Enter Error_Handler\n");
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1) {
    }
    /* USER CODE END Error_Handler_Debug */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void)
{
    LL_FLASH_SetLatency(LL_FLASH_LATENCY_4);
    while (LL_FLASH_GetLatency() != LL_FLASH_LATENCY_4) {
    }
    LL_PWR_ConfigSupply(LL_PWR_LDO_SUPPLY);
    LL_PWR_SetRegulVoltageScaling(LL_PWR_REGU_VOLTAGE_SCALE0);
    while (LL_PWR_IsActiveFlag_VOS() == 0) {
    }
    LL_RCC_HSE_Enable();

    /* Wait till HSE is ready */
    while (LL_RCC_HSE_IsReady() != 1) {
    }
    LL_PWR_EnableBkUpAccess();
    LL_RCC_LSE_SetDriveCapability(LL_RCC_LSEDRIVE_LOW);
    LL_RCC_LSE_Enable();

    /* Wait till LSE is ready */
    while (LL_RCC_LSE_IsReady() != 1) {
    }
    LL_RCC_PLL_SetSource(LL_RCC_PLLSOURCE_HSE);
    LL_RCC_PLL1P_Enable();
    LL_RCC_PLL1Q_Enable();
    LL_RCC_PLL1_SetVCOInputRange(LL_RCC_PLLINPUTRANGE_8_16);
    LL_RCC_PLL1_SetVCOOutputRange(LL_RCC_PLLVCORANGE_WIDE);
    LL_RCC_PLL1_SetM(2);
    LL_RCC_PLL1_SetN(120);
    LL_RCC_PLL1_SetP(2);
    LL_RCC_PLL1_SetQ(20);
    LL_RCC_PLL1_SetR(2);
    LL_RCC_PLL1_Enable();

    /* Wait till PLL is ready */
    while (LL_RCC_PLL1_IsReady() != 1) {
    }

    /* Intermediate AHB prescaler 2 when target frequency clock is higher than 80 MHz */
    LL_RCC_SetAHBPrescaler(LL_RCC_AHB_DIV_2);

    LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_PLL1);

    /* Wait till System clock is ready */
    while (LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_PLL1) {
    }
    LL_RCC_SetSysPrescaler(LL_RCC_SYSCLK_DIV_1);
    LL_RCC_SetAHBPrescaler(LL_RCC_AHB_DIV_2);
    LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_2);
    LL_RCC_SetAPB2Prescaler(LL_RCC_APB2_DIV_2);
    LL_RCC_SetAPB3Prescaler(LL_RCC_APB3_DIV_2);
    LL_RCC_SetAPB4Prescaler(LL_RCC_APB4_DIV_2);
    LL_SetSystemCoreClock(480000000);

    /* Update the time base */
    if (HAL_InitTick(TICK_INT_PRIORITY) != HAL_OK) {
        Error_Handler();
    }

    /* Peripherals Common Clock Configuration */
    LL_RCC_PLL2P_Enable();
    LL_RCC_PLL2Q_Enable();
    LL_RCC_PLL2_SetVCOInputRange(LL_RCC_PLLINPUTRANGE_8_16);
    LL_RCC_PLL2_SetVCOOutputRange(LL_RCC_PLLVCORANGE_MEDIUM);
    LL_RCC_PLL2_SetM(1);
    LL_RCC_PLL2_SetN(10);
    LL_RCC_PLL2_SetP(2);
    LL_RCC_PLL2_SetQ(2);
    LL_RCC_PLL2_SetR(2);
    LL_RCC_PLL2_Enable();

    /* Wait till PLL is ready */
    while (LL_RCC_PLL2_IsReady() != 1) {
    }
}

/* this function will be called before rtos start, which is not in the thread context */
void bsp_early_initialize(void)
{
    /* CPU config */
    CPU_Config();

    /* init system heap */
    rt_system_heap_init((void*)SYSTEM_FREE_MEM_BEGIN, (void*)SYSTEM_FREE_MEM_END);

    /* HAL library initialization */
    HAL_Init();

    /* System clock initialization */
    SystemClock_Config();

    /* gpio driver init */
    RT_CHECK(drv_gpio_init());

    /* usart driver init */
    RT_CHECK(drv_usart_init());

    /* init console to enable console output */
    FMT_CHECK(console_init());

    /* systick driver init */
    RT_CHECK(drv_systick_init());

    /* i2c driver init */
    RT_CHECK(drv_i2c_init());

    /* spi driver init */
    RT_CHECK(drv_spi_init());

    /* pwm driver init */
    RT_CHECK(drv_act_init());

    /* can driver init */
    RT_CHECK(drv_fdcan_init());

    /* init remote controller driver */
    RT_CHECK(drv_rc_init());

    /* init rtc driver */
    RT_CHECK(drv_rtc_init());

    /* system statistic module */
    FMT_CHECK(sys_stat_init());
}

/* this function will be called after rtos start, which is in thread context */
void bsp_initialize(void)
{
    /* system time module init */
    FMT_CHECK(systime_init());

    /* start recording boot log */
    FMT_CHECK(boot_log_init());

    /* init uMCN */
    FMT_CHECK(mcn_init());

    /* create workqueue */
    FMT_CHECK(workqueue_manager_init());

    /* init storage devices */
    RT_CHECK(drv_sdio_init());
    RT_CHECK(drv_gd25qxx_init("spi5_dev1", "mtdblk0"));
    /* init file system */
    FMT_CHECK(file_manager_init(mnt_table));

    /* init parameter system */
    FMT_CHECK(param_init());

    /* init mavproxy */
    FMT_CHECK(mavproxy_init());

    /* init usbd_cdc */
    RT_CHECK(drv_usb_cdc_init());

    /* adc driver init */
    RT_CHECK(drv_adc_init());

    /* init rt_workqueue, which is used by tcpip stack */
    FMT_CHECK(rt_work_sys_workqueue_init());

    /* init lwip */
    extern int lwip_system_init();
    FMT_CHECK(lwip_system_init());

    /* eth driver init */
    RT_CHECK(drv_eth_init());

#if defined(FMT_USING_SIH) || defined(FMT_USING_HIL)
    FMT_CHECK(advertise_sensor_imu(0));
    FMT_CHECK(advertise_sensor_mag(0));
    FMT_CHECK(advertise_sensor_baro(0));
    FMT_CHECK(advertise_sensor_gps(0));
    FMT_CHECK(advertise_sensor_airspeed(0));
#else
    /* init onboard sensors */
    RT_CHECK(drv_bmi088_init("spi4_dev1", "spi4_dev2", "gyro0", "accel0", 0));
    RT_CHECK(drv_bmm150_init("spi4_dev4", "mag0", 0));
    // RT_CHECK(drv_qmc5883l_init("i2c1_dev2", "mag0", EXTERNAL_DEV | 0));
    RT_CHECK(drv_spl06_init("spi1_dev1", "barometer"));
    // RT_CHECK(drv_tofsense_init("serial5"));
    // RT_CHECK(drv_mtf_01_init("serial5"));

    FMT_CHECK(register_sensor_imu("gyro0", "accel0", 0));
    /* the compass and baro are registered in bsp_post_initialize(), after
     * the [dronecan] config is read */
    FMT_CHECK(advertise_sensor_optflow(0));
    FMT_CHECK(advertise_sensor_rangefinder(0));

    if (strcmp(STR(VEHICLE_TYPE), "Fixwing") == 0 || strcmp(STR(VEHICLE_TYPE), "VTOL") == 0) {
        if (drv_ms4525_init("i2c3_dev1", "airspeed") == RT_EOK) {
            FMT_CHECK(register_sensor_airspeed("airspeed"));
        } else {
            printf("airspeed sensor init failed!\n");
        }
    }

    /* heater driver init */
    RT_CHECK(drv_heater_init("spi4_dev3"));
#endif

    /* DroneCAN ESCs, the [actuator] config maps the outputs to it */
    RT_CHECK(drv_esc_dronecan_init("can_esc"));

    /* init finsh */
    finsh_system_init();
    /* Mount finsh to console after finsh system init */
    FMT_CHECK(console_enable_input());

#ifdef FMT_USING_UNIT_TEST
    utest_init();
#endif
}

/*
 * DroneCAN node on can1 / can2 (the [dronecan] table), with the sensors:
 * - mag: the BMM150 and a DroneCAN compass, the primary one is mag0 and the
 *   backup mag1, each with the calibration of its number;
 * - baro: the SPL06 and a DroneCAN baro;
 * - gps: the [gnss] receiver and a DroneCAN one. The [gnss] driver registers
 *   itself later, as the backup if there is a primary already.
 * The sensor hub takes the backup when the primary is lost.
 */
static void bsp_sensors_dronecan_init(void)
{
    const dronecan_config* can_cfg = dronecan_get_config();
    bool can_mag = false, can_baro = false, can_gps = false;

    if (can_cfg->enable) {
        if (dronecan_init((const char* const*)can_cfg->device, can_cfg->device_num, can_cfg->node_id) != FMT_EOK) {
            console_printf("dronecan init fail\n");
        } else {
            if (can_cfg->dna_server && dronecan_dna_server_init() != FMT_EOK) {
                console_printf("dronecan dna server init fail\n");
            }
            if (can_cfg->time_sync && dronecan_timesync_init() != FMT_EOK) {
                console_printf("dronecan time sync init fail\n");
            }
            can_mag = can_cfg->mag && drv_mag_dronecan_init("mag_can", EXTERNAL_DEV) == RT_EOK;
            can_baro = can_cfg->baro && drv_baro_dronecan_init("baro_can") == RT_EOK;
            can_gps = can_cfg->gps && drv_gps_dronecan_init("gps_can") == RT_EOK;
            if (can_cfg->mag && !can_mag) {
                console_printf("dronecan mag init fail\n");
            }
            if (can_cfg->baro && !can_baro) {
                console_printf("dronecan baro init fail\n");
            }
            if (can_cfg->gps && !can_gps) {
                console_printf("dronecan gps init fail\n");
            }
        }
    }

#if !defined(FMT_USING_SIH) && !defined(FMT_USING_HIL)
    if (can_mag) {
        FMT_CHECK(register_sensor_mag("mag_can", can_cfg->mag == DRONECAN_SENSOR_BACKUP ? 1 : 0));
        FMT_CHECK(register_sensor_mag("mag0", can_cfg->mag == DRONECAN_SENSOR_BACKUP ? 0 : 1));
    } else {
        FMT_CHECK(register_sensor_mag("mag0", 0));
    }

    if (can_baro && can_cfg->baro == DRONECAN_SENSOR_PRIMARY) {
        FMT_CHECK(register_sensor_barometer("baro_can"));
        FMT_CHECK(register_sensor_barometer_backup("barometer"));
    } else {
        FMT_CHECK(register_sensor_barometer("barometer"));
        if (can_baro) {
            FMT_CHECK(register_sensor_barometer_backup("baro_can"));
        }
    }

    if (can_gps) {
        if (can_cfg->gps == DRONECAN_SENSOR_BACKUP) {
            FMT_CHECK(register_sensor_gps_backup("gps_can"));
        } else {
            FMT_CHECK(register_sensor_gps("gps_can"));
        }
    }
#endif
}

void bsp_post_initialize(void)
{
    if (bsp_parse_toml_sysconfig(toml_parse_config_file(SYS_CONFIG_FILE)) != FMT_EOK) {
        /* use default system configuration */
        FMT_CHECK(bsp_parse_toml_sysconfig(toml_parse_config_string(default_conf)));
        printf("Default configuration loaded.\n");
    }

    /* DroneCAN, and the compass, baro and maybe the gps on it */
    bsp_sensors_dronecan_init();

    /* init gnss, after a DroneCAN gps that is the primary one */
    FMT_CHECK(gnss_init());

    /* init rc */
    FMT_CHECK(pilot_cmd_init());

    /* init gcs */
    FMT_CHECK(gcs_cmd_init());

    /* init auto command */
    FMT_CHECK(auto_cmd_init());

    /* init mission data */
    FMT_CHECK(mission_data_init());

    /* init actuator */
    FMT_CHECK(actuator_init());

    /* start device message queue work */
    FMT_CHECK(devmq_start_work());

    /* init led control */
    FMT_CHECK(led_control_init());

    /* initialize power management unit */
    FMT_CHECK(pmu_init("adc0"));

    /* show system information */
    bsp_show_information();

    /* execute init script */
    msh_exec_script(SYS_INIT_SCRIPT, strlen(SYS_INIT_SCRIPT));

    /* dump boot log to file */
    boot_log_dump();
}

/**
 * This function will initial STM32 board.
 */
void rt_hw_board_init()
{
    bsp_early_initialize();
}
