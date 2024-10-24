#include "bme680.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"
#include <string.h>

static struct bme68x_dev bme;
static i2c_inst_t *i2c_port;

//BME68x API I2C read function
BME68X_INTF_RET_TYPE bme68x_i2c_read(uint8_t reg_addr, uint8_t *reg_data, uint32_t len, void *intf_ptr) {
    i2c_write_blocking(i2c_port, BME680_I2C_ADDR, &reg_addr, 1, true);
    i2c_read_blocking(i2c_port, BME680_I2C_ADDR, reg_data, len, false);
    return 0;
}

//BME68x API I2C write function
BME68X_INTF_RET_TYPE bme68x_i2c_write(uint8_t reg_addr, const uint8_t *reg_data, uint32_t len, void *intf_ptr) {
    uint8_t buf[len + 1];
    buf[0] = reg_addr;
    memcpy(buf + 1, reg_data, len);
    i2c_write_blocking(i2c_port, BME680_I2C_ADDR, buf, len + 1, false);
    return 0;
}

//BME68x API delay function
void bme68x_delay_us(uint32_t period, void *intf_ptr) {
    sleep_us(period);
}

bool bme680_init(i2c_inst_t *i2c_inst) {
    i2c_port = i2c_inst;
    
    //initialize I2C peripheral
    i2c_init(i2c_port, BME680_I2C_FREQ);
    gpio_set_function(BME680_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(BME680_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(BME680_SDA_PIN);
    gpio_pull_up(BME680_SCL_PIN);

    //initialize sensor
    bme.intf = BME68X_I2C_INTF;
    bme.read = bme68x_i2c_read;
    bme.write = bme68x_i2c_write;
    bme.delay_us = bme68x_delay_us;
    bme.intf_ptr = i2c_inst;
    bme.amb_temp = 25;

    int8_t rslt = bme68x_init(&bme);
    if (rslt != BME68X_OK) {
        return false;
    }

    //Initialize besc library
    bsec_library_return_t ret = bsec_init();
    if (ret != BSEC_OK) {
        return false;
    }

    //Config besc virtual sensors
    bsec_sensor_configuration_t requested_virtual_sensors[4];
    uint8_t n_requested_virtual_sensors = 4;

    //Config sensor settings array
    bsec_sensor_configuration_t required_sensor_settings[BSEC_MAX_PHYSICAL_SENSOR];
    uint8_t n_required_sensor_settings = BSEC_MAX_PHYSICAL_SENSOR;

    //set virtual sensors
    requested_virtual_sensors[0].sensor_id = BSEC_OUTPUT_IAQ;
    requested_virtual_sensors[0].sample_rate = BSEC_SAMPLE_RATE_LP;

    requested_virtual_sensors[1].sensor_id = BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_TEMPERATURE;
    requested_virtual_sensors[1].sample_rate = BSEC_SAMPLE_RATE_LP;

    requested_virtual_sensors[2].sensor_id = BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_HUMIDITY;
    requested_virtual_sensors[2].sample_rate = BSEC_SAMPLE_RATE_LP;

    requested_virtual_sensors[3].sensor_id = BSEC_OUTPUT_BREATH_VOC_EQUIVALENT;
    requested_virtual_sensors[3].sample_rate = BSEC_SAMPLE_RATE_LP;

    //subscribe to virtual sensors and get sensor configs
    ret = bsec_update_subscription(requested_virtual_sensors,
                                 n_requested_virtual_sensors,
                                 required_sensor_settings,
                                 &n_required_sensor_settings);
    if (ret != BSEC_OK) {
        return false;
    }

    //config sensor settings
    struct bme68x_conf conf;
    conf.filter = BME68X_FILTER_SIZE_3;
    conf.odr = BME68X_ODR_NONE;
    conf.os_hum = BME68X_OS_16X;
    conf.os_pres = BME68X_OS_1X;
    conf.os_temp = BME68X_OS_2X;

    rslt = bme68x_set_conf(&conf, &bme);
    if (rslt != BME68X_OK) {
        return false;
    }

    //configure gas heater
    struct bme68x_heatr_conf heatr_conf;
    heatr_conf.enable = BME68X_ENABLE;
    heatr_conf.heatr_temp = 320; // 320°C
    heatr_conf.heatr_dur = 150;  // 150ms
    rslt = bme68x_set_heatr_conf(BME68X_FORCED_MODE, &heatr_conf, &bme);
    if (rslt != BME68X_OK) {
        return false;
    }

    return true;
}

bool bme680_read_data(air_quality_t *data) {
    struct bme68x_data sensor_data;
    uint8_t n_fields;
    
    int8_t rslt = bme68x_set_op_mode(BME68X_FORCED_MODE, &bme);
    if (rslt != BME68X_OK) return false;

    rslt = bme68x_get_data(BME68X_FORCED_MODE, &sensor_data, &n_fields, &bme);
    if (rslt != BME68X_OK) return false;

    if (sensor_data.status & BME68X_NEW_DATA_MSK) {
        bsec_input_t inputs[4];
        uint8_t n_inputs = 0;

        inputs[n_inputs].sensor_id = BSEC_INPUT_TEMPERATURE;
        inputs[n_inputs].signal = sensor_data.temperature;
        inputs[n_inputs].time_stamp = time_us_64();
        n_inputs++;

        inputs[n_inputs].sensor_id = BSEC_INPUT_HUMIDITY;
        inputs[n_inputs].signal = sensor_data.humidity;
        inputs[n_inputs].time_stamp = time_us_64();
        n_inputs++;

        inputs[n_inputs].sensor_id = BSEC_INPUT_PRESSURE;
        inputs[n_inputs].signal = sensor_data.pressure;
        inputs[n_inputs].time_stamp = time_us_64();
        n_inputs++;

        inputs[n_inputs].sensor_id = BSEC_INPUT_GASRESISTOR;
        inputs[n_inputs].signal = sensor_data.gas_resistance;
        inputs[n_inputs].time_stamp = time_us_64();
        n_inputs++;

        //process signals
        bsec_output_t outputs[4];
        uint8_t n_outputs = 4;
        
        bsec_do_steps(inputs, n_inputs, outputs, &n_outputs);

        //update data structure with outputs
        for (int i = 0; i < n_outputs; i++) {
            switch (outputs[i].sensor_id) {
                case BSEC_OUTPUT_IAQ:
                    data->iaq = outputs[i].signal;
                    data->iaq_accuracy = outputs[i].accuracy;
                    break;
                case BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_TEMPERATURE:
                    data->temperature = outputs[i].signal;
                    break;
                case BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_HUMIDITY:
                    data->humidity = outputs[i].signal;
                    break;
                case BSEC_OUTPUT_BREATH_VOC_EQUIVALENT:
                    data->voc = outputs[i].signal;
                    break;
            }
        }
        
        data->pressure = sensor_data.pressure;
        return true;
    }
    
    return false;
}