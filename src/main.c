#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "sensors/bme680.h"
#include "sensors/pmsa003.h"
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

    // Initialize BME680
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

    // Initialize PMSA003
    printf("Initializing PMSA003 sensor...\n");
    pmsa003_init(i2c1);
    printf("PMSA003 initialized\n");

    sleep_ms(100);

    printf("Initializing BLE service...\n");
    if (start_ble_service() != 0) {
        printf("BLE service initialization failed\n");
        return -1;
    }
    printf("BLE service started successfully\n");

    air_quality_t data;
    sensor_data ble_data;
    pmsa003_data_t pmsa_data;
    uint32_t reading_count = 0;

    printf("Entering main loop\n");
    while (1) {
        bool bme_success = bme680_read_data(&data);
        bool pmsa_success = pmsa003_read_data(&pmsa_data);

        if (bme_success) {
            ble_data.temperature = data.temperature;
            ble_data.humidity = data.humidity;
            ble_data.pressure = data.pressure;
            ble_data.gas_resistance = data.gas_resistance;
            ble_data.voc_ppm = data.voc_ppm;
        } else {
            printf("Failed to read BME680 data\n");
        }

        if (pmsa_success) {
            ble_data.pm25 = (float)pmsa_data.pm2_5_env;
        } else {
            printf("Failed to read PMSA003 data\n");
            ble_data.pm25 = 0.0f;
        }

        update_sensor_data(&ble_data);

        printf("\nReading #%lu:\n", ++reading_count);
        if (bme_success) {
            printf("Temperature: %.2f°C\n", data.temperature);
            printf("Humidity: %.2f%%\n", data.humidity);
            printf("Pressure: %.2f Pa\n", data.pressure);
            printf("Gas Resistance: %.2f kΩ\n", data.gas_resistance);
            printf("VOC: %.2f PPM\n", data.voc_ppm);
        }
        if (pmsa_success) {
            printf("PM2.5: %.2f µg/m³\n", (float)pmsa_data.pm2_5_env);
        }

        sleep_ms(BME680_SAMPLE_PERIOD_MS);
    }
}