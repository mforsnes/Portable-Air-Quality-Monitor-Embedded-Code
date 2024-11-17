#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "sensors/bme680.h"
#include "config/config.h"
#include "ble/ble_service.h"
#include "hardware/gpio.h"

int main() {
    stdio_init_all();
    sleep_ms(SERIAL_INIT_DELAY_MS);
    printf("\nStarting initialization...\n");

    if (cyw43_arch_init()) {
        printf("CYW43 initialization failed\n");
        return -1;
    }
    printf("CYW43 initialized successfully\n");

    sleep_ms(100);

    printf("Initializing BME680 sensor...\n");
    if (!bme680_init(i2c0)) {
        printf("BME680 initialization failed\n");
        while(1) {
            cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
            sleep_ms(100);
            cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
            sleep_ms(100);
        }
    }
    printf("BME680 initialized successfully\n");

    sleep_ms(100);

    printf("Initializing BLE service...\n");
    if (start_ble_service() != 0) {
        printf("BLE service initialization failed\n");
        return -1;
    }
    printf("BLE service started successfully\n");

    air_quality_t data;
    sensor_data ble_data;
    uint32_t reading_count = 0;

    printf("Entering main loop\n");
    while (1) {
        if (bme680_read_data(&data)) {
            ble_data.temperature = data.temperature;
            ble_data.humidity = data.humidity;
            ble_data.pressure = data.pressure;
            ble_data.gas_resistance = data.gas_resistance;
            ble_data.voc_ppm = data.voc_ppm;
            ble_data.pm25 = 0.0f;

            update_sensor_data(&ble_data);  data,

            printf("\nReading #%lu:\n", ++reading_count);
            printf("Temperature: %.2f°C\n", data.temperature);
            printf("Humidity: %.2f%%\n", data.humidity);
            printf("Pressure: %.2f Pa\n", data.pressure);
            printf("Gas Resistance: %.2f kΩ\n", data.gas_resistance);
            printf("VOC: %.2f PPM\n", data.voc_ppm);
        } else {
            printf("Failed to read sensor data\n");
        }

        sleep_ms(BME680_SAMPLE_PERIOD_MS);
    }
}