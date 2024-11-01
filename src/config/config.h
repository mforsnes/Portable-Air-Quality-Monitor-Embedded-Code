#ifndef CONFIG_H
#define CONFIG_H

#include "pin_config.h"

//General timing configs
#define MAIN_LOOP_DELAY_MS        1000    //main loop delay
#define SERIAL_INIT_DELAY_MS      6000    //USB serial initialization delay

//BME680 configs
#define BME680_SAMPLE_PERIOD_MS     3000       //sample rate in ms
#define BME680_HEATER_DURATION_MS   150        //heater duration in ms
#define BME680_WARMUP_TIME_MS       250        //sensor warmup time
#define BME680_VOC_MAX_PPM          10000.0f   //max reasonable VOC ppm value

//Static baseline values for clean air calibration
#define VOC_BASELINE_TEMP        15.00f     //calibration temperature (degrees C)
#define VOC_BASELINE_HUM         44.37f     //calibration humidity (percent humidity)
#define VOC_BASELINE_RESISTANCE  55.12f    //calibration gas resistance (kilo ohms)

// Temperature compensation coefficients
#define VOC_TEMP_QUAD_COEFF     0.0018f
#define VOC_TEMP_LINEAR_COEFF   -0.04f
#define VOC_TEMP_CONST          1.0f

// Humidity compensation coefficients
#define VOC_HUM_QUAD_COEFF      0.0025f
#define VOC_HUM_LINEAR_COEFF    -0.15f
#define VOC_HUM_CONST           1.0f

// Resistance validation thresholds
#define VOC_MIN_GAS_RESISTANCE   5.0f     // Minimum valid resistance (kilo ohms)
#define VOC_MAX_GAS_RESISTANCE   50.0f    // Maximum valid resistance (kilo ohms)




#endif //CONFIG_H
