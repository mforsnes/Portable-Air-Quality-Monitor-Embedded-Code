cmake_minimum_required(VERSION 3.28)
project(untitled C)

set(CMAKE_C_STANDARD 11)

add_executable(untitled src/main.c
        src/config.h
        src/sensors/bme680.c
        src/sensors/bme680.h
        src/ble/ble_service.c
        src/ble/ble_service.h)
