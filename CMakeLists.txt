cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)

project(pico C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(pico
        src/main.c
        src/sensors/pmsa003.c
        src/sensors/bme680.c
        src/sensors/lis3.c
        src/ble/ble_service.c
        src/config/pin_config.h
        src/utils/timer.c
        src/utils/timer.h
        src/utils/circular_buffer.c
        src/utils/circular_buffer.h
)

target_link_libraries(pico
        pico_stdlib
        hardware_i2c
        hardware_spi
        hardware_ble
)

#Enable usb output, disable uart output
pico_enable_stdio_usb(pico 1)
pico_enable_stdio_uart(pico 0)

#Create map/bin/hex/uf2 file
pico_add_extra_outputs(pico)
