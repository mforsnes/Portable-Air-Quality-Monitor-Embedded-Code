#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "sensors/bme680.h"
#include "config/config.h"

int main() {
    stdio_init_all();
    sleep_ms(SERIAL_INIT_DELAY_MS); //delay for USB serial monitoring

    printf("\nInitializing BME680 sensor...\n");

    //Need to initialize to use LED
    //This can be removed after debugging
    if (cyw43_arch_init()) {
        printf("WiFi chip init failed!\n");
        return -1;
    }

    //This block is for sensor initialization
    //Led functionality for debugging
    //LED will start flashing if a sensor has failed to initialize
    if (!bme680_init(i2c0)) {
        printf("BME680 initialization failed!\n");
        while(1) {
            cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
            sleep_ms(100);
            cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
            sleep_ms(100);
        }
    }

    printf("BME680 initialized successfully!\n");
    air_quality_t data;
    uint32_t reading_count = 0;

    //BME680 sensor read loop
    while (1) {
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);

        if (bme680_read_data(&data)) {
            printf("\nReading #%lu:\n", ++reading_count);
            printf("Temperature: %.2f °C\n", data.temperature);
            printf("Humidity: %.2f %%\n", data.humidity);
            printf("Pressure: %.2f Pa\n", data.pressure);
            printf("Gas Resistance: %.2f kΩ\n", data.gas_resistance);
            printf("VOC: %.2f PPM\n", data.voc_ppm);
        } else {
            printf("Failed to read sensor data\n");
        }

        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
        sleep_ms(BME680_SAMPLE_PERIOD_MS);
    }
}