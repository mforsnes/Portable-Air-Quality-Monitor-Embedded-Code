#ifndef BME680_H
#define BME680_H

#include "sensorutils/bme68x/bme68x.h"
#include "sensorutils/bsec/inc/bsec_interface.h"
#include "hardware/i2c.h"
#include <stdbool.h>

//I2C config
#define BME680_I2C_ADDR         BME68X_I2C_ADDR_LOW  //0x76
#define BME680_I2C_ADDR_ALT     BME68X_I2C_ADDR_HIGH //0x77
#define BME680_SDA_PIN          6
#define BME680_SCL_PIN          7
#define BME680_I2C_FREQ         400000               //400 khz

typedef struct {
    float temperature;    //degrees C
    float humidity;       //%
    float pressure;       //pascal
    float iaq;            //indoor air quality index
    uint8_t iaq_accuracy; //0-3
    float voc;            //VOC in ppm
} air_quality_t;

bool bme680_init(i2c_inst_t *i2c_inst);
bool bme680_read_data(air_quality_t *data);

#endif