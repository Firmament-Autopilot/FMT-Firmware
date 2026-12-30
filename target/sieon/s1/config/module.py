# Modify this file to decide which module are compiled

MODULES = [
    'calibration/*.c',
    'console/*.c',
    'config/*.c',
    'osd_msp/*.c',
    'system/*.c',
    'ipc/*.c',
    'syscmd/*.c',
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

# Optional: files to exclude from MODULES (SCons glob patterns).
MODULES_EXCLUDE = [
    'syscmd/cmd_fmtio.c',
]

MODULES_CPPPATH = [
    'calibration',
]
