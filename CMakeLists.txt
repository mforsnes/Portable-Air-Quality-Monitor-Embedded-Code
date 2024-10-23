cmake_minimum_required(VERSION 3.28)
project(untitled C)

set(CMAKE_C_STANDARD 11)

add_executable(untitled src/main.c
        src/config.h
        src/sensors/bme680.c
        src/sensors/bme680.h
        src/ble/ble_service.c
        src/ble/ble_service.h
        src/power_config.h
        src/power/power_manager.c
        src/power/power_manager.h
        src/power/sleep_modes.c
        src/power/sleep_modes.h
        src/sensors/lis3.c
        src/sensors/lis3.h
        src/sensors/pmsa003.c
        src/sensors/pmsa003.h)
