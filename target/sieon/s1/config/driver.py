# Modify this file to decide which drivers are compiled

DRIVERS = [
    'actuator/esc_dronecan.c',
    'barometer/baro_dronecan.c',
    'barometer/spl06.c',
    'gps/gps_ubx.c',
    'gps/gps_nmea.c',
    'gps/gps_dronecan.c',
    'imu/bmi088.c',
    'imu/icm42688p.c',
    'mag/bmm150.c',
    'mag/mag_dronecan.c',
    'mag/qmc5883l.c',
    'airspeed/ms4525.c',
    'mtd/gd25qxx.c',
    'range_finder/tofsense.c',
    'rgb_led/rgb_dronecan.c',
    'vision_flow/mtf_01.c',
]

DRIVERS_CPPPATH = []