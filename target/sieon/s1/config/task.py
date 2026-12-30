# Modify this file to decide which task are compiled

TASKS = [
    'comm/*.c',
    'logger/*.c',
    'status/*.c',
    'vehicle/normal/*.c',
    'sensor/*.c',
    # 'sim/*.c',
]

# Optional: files to exclude from TASKS (SCons glob patterns).
TASKS_EXCLUDE = []

TASKS_CPPPATH = []
