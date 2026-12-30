# Modify this file to decide which module are compiled

MODULES = [
    'calibration/*.c',
    'console/*.c',
    'config/*.c',
    'osd_msp/*.c',
    'osd_msp/*.c',
    'system/*.c',
    'ipc/*.c',
    # 'syscmd/*.c',
    'file_manager/*.c',
    'ftp/*.c',
    "log/*.c",
    "param/*.c",
    'utils/*.c',
    'mavproxy/*.c',
    'sensor/*.c',
    'sysio/*.c',
    'toml/*.c',
    'workqueue/*.c',
    'math/*.c',
    'filter/*.c',
    'task_manager/*.c',
    'pmu/*.c',
    'heater/*.c',
]

MODULES += [
    'syscmd/optparse.c',
    'syscmd/syscmd.c',
    'syscmd/cmd_ps.c',
    'syscmd/cmd_test.c',
    'syscmd/cmd_param.c',
    'syscmd/cmd_boot_log.c',
    'syscmd/cmd_mcn.c',
    'syscmd/cmd_act.c',
    'syscmd/cmd_task.c',
    'syscmd/cmd_mlog.c',
    'syscmd/cmd_calib.c',
    'syscmd/cmd_exec.c',
    'syscmd/cmd_delay.c',
    'syscmd/cmd_dshot.c',
    'syscmd/cmd_time.c',
]

MODULES_CPPPATH = [
    'calibration',
]
