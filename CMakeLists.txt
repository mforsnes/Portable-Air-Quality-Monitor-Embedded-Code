cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(air_quality_monitor C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

#BME68x api library
add_library(bme68x_api
        src/sensors/sensorutils/bme68x/bme68x.c
)

target_include_directories(bme68x_api PUBLIC
        src/sensors/sensorutils/bme68x
)

#besc library
add_library(bsec STATIC IMPORTED)
set_target_properties(bsec PROPERTIES
        IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/src/sensors/sensorutils/bsec/lib/libalgobsec.a"
        INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/src/sensors/sensorutils/bsec/inc"
)

#main executable
add_executable(${PROJECT_NAME}
        src/main.c
        src/sensors/bme680.c
)

#enable USB output, disable UART output
pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)

#link libraries
target_link_libraries(${PROJECT_NAME}
        pico_stdlib
        hardware_i2c
        bme68x_api
        bsec
)


target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

#create map/bin/hex/uf2 files
pico_add_extra_outputs(${PROJECT_NAME})