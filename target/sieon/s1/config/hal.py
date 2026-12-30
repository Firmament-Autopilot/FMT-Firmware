# Modify this file to decide which hal device are compiled

HAL = [
    'serial/*.c',
    'systick/*.c',
    'sd/*.c',
    'mtd/*.c',
    'usb/usbd_cdc.c',
    'pin/*.c',
    'spi/*.c',
    'gyro/*.c',
    'accel/*.c',
    'mag/*.c',
    'barometer/*.c',
    'gps/*.c',
    'airspeed/*.c',
    'i2c/*.c',
    'actuator/*.c',
    'rc/*.c',
    'can/*.c',
    'adc/*.c',
    'eth/*.c',
    'rtc/*.c',
]

# Optional: files to exclude from HAL (SCons glob patterns).
HAL_EXCLUDE = []

HAL_CPPPATH = []
