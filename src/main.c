#include <stdio.h>
#include "pico/stdlib.h"
#include "sensors/bme680.h"

int main() {
    stdio_init_all();

    //delay to wait for usb to be connected
    sleep_ms(3000);

    printf("Initializing BME680...\n");

    if (!bme680_init(i2c0)) {
        printf("BME680 initialization failed!\n");
        return -1;
    }

    printf("BME680 initialized successfully!\n");

    air_quality_t data;

    while (1) {
        if (bme680_read_data(&data)) {
            printf("\nReadings:\n");
            printf("Temperature: %.2f °C\n", data.temperature);
            printf("Humidity: %.2f %%\n", data.humidity);
            printf("Pressure: %.2f Pa\n", data.pressure);
            printf("VOC: %.2f ppm\n", data.voc);
            printf("IAQ: %.2f (accuracy: %d)\n", data.iaq, data.iaq_accuracy);
        } else {
            printf("Failed to read sensor data\n");
        }

        sleep_ms(3000);  //sample rate of 3s for 'low power' mode
    }

    return 0;
}