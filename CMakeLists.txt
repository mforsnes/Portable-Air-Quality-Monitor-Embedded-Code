cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(air_quality_monitor C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

set(PICO_BOARD pico_w)
#commented out as not necessary, but if issues with cmake finding pico sdk could be useful
#set(PICO_SDK_PATH "C:/Users/Mark/CLionProjects/pico-sdk")

pico_sdk_init()

add_executable(${PROJECT_NAME}
        src/main.c
        src/sensors/bme680.c
        src/sensors/sensorutils/bme68x/bme68x.c
)

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/sensors
        ${CMAKE_SOURCE_DIR}/src/sensors/sensorutils/bme68x
)

target_link_libraries(${PROJECT_NAME}
        pico_stdlib
        hardware_i2c
        pico_cyw43_arch_none
        m
)

pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)

pico_add_extra_outputs(${PROJECT_NAME})