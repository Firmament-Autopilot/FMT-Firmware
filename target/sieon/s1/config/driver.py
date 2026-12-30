# Modify this file to decide which drivers are compiled

DRIVERS = [
    'barometer/spl06.c',
    'gps/gps_ubx.c',
    'gps/gps_nmea.c',
    'imu/bmi088.c',
    'imu/icm42688p.c',
    'mag/bmm150.c',
    'mag/qmc5883l.c',
    'airspeed/ms4525.c',
    'mtd/gd25qxx.c',
    'range_finder/tofsense.c',
    'vision_flow/mtf_01.c',
]

# Optional: files to exclude from DRIVERS (SCons glob patterns).
DRIVERS_EXCLUDE = []

DRIVERS_CPPPATH = []
