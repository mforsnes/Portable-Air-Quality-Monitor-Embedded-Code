//
// Created by Mark on 10/23/2024.
//

#include <stdio.h>
#include <math.h>
#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "hardware/i2c.h"
#include "lis3.h"

const float NO_MOVEMENT_THRESH = 0.02f;
const float ACCEL_GRAV = 9.81f;

static i2c_inst_t *i2c_port;

// operation modes:
// 0 - low power mode (1 ms turn on time)
// 1 - normal mode (1.6 ms turn on time)
// (unused) 2 - high resolution mode (7/ODR ms turn on time)
void LIS3_init(i2c_inst_t *i2c_inst, int operation_mode) {
	printf("Starting LIS3DH initialization...\n");
    i2c_port = i2c_inst;

    // i2c initialization
    i2c_init(i2c_port, LIS3_I2C_FREQ);
    gpio_set_function(LIS3_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(LIS3_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(LIS3_SDA_PIN);
    gpio_pull_up(LIS3_SCL_PIN);
    // make the I2C pins available to picotool
    bi_decl(bi_2pins_with_func(PICO_DEFAULT_I2C_SDA_PIN, PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C));

 	uint8_t buf[2];
    // turn low power mode and 5.376 kHz on
	if (operation_mode == 0) {
        buf[0] = CTRL_REG1;
		buf[1] = 0x9F;
		int err = i2c_write_blocking(i2c_default, LIS3_I2C_ADDR, buf, 2, false);
        if (err < 0) {

    // turn normal mode and 1.314 kHz on
    } else if (operation_mode == 1) {
      	buf[0] = CTRL_REG1;
		buf[1] = 0x97;
		i2c_write_blocking(i2c_default, LIS3_I2C_ADDR, buf, 2, false);
    }
}

// reg is address of lsb
uint16_t LIS3_read_axes(uint8_t reg_l, uint8_t reg_h) {
	uint8_t lsb;
    uint8_t msb;
    i2c_write_blocking(i2c_default, LIS3_I2C_ADDR, &reg_l, 1, true);
    i2c_read_blocking(i2c_default, LIS3_I2C_ADDR, &lsb, 1, false);

    i2c_write_blocking(i2c_default, LIS3_I2C_ADDR, &reg_h, 1, true);
    i2c_read_blocking(i2c_default, LIS3_I2C_ADDR, &msb, 1, false);

    return (msb << 8) | lsb; // combine msb and lsb
}

lis3_data_t LIS3_read_data() {
  	lis3_data_t data;
	data.x = LIS3_read_axes(OUT_X_L, OUT_X_H);
    data.y = LIS3_read_axes(OUT_Y_L, OUT_Y_H);
    data.z = LIS3_read_axes(OUT_Z_L, OUT_Z_H);
    return data;
}

// perform vector difference to determine movement
bool LIS3_not_moving(lis3_data_t curr_data) {
    float magnitude = sqrt(pow(curr_data.x, 2) + pow(curr_data.y, 2) + pow(curr_data.z, 2));
	if (magnitude > ACCEL_GRAV + NO_MOVEMENT_THRESH) {
		return false;
	}
    return true;
}