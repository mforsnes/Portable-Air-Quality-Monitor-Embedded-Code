//
// Created by Mark on 10/23/2024.
//

#ifndef LIS3_H
#define LIS3_H

#include <cstdint>
#include <cstring>

#define LIS3_I2C_ADDR 0x18

#define LIS3_I2C_FREQ

#define CTRL_REG1 0x20
#define CTRL_REG4 0x23

#define OUT_X_L 0x28
#define OUT_X_H 0x29
#define OUT_Y_L 0x2A
#define OUT_Y_H 0x2B
#define OUT_Z_L 0x2C
#define OUT_Z_H 0x2D

typedef struct
{
  uint16_t x;
  uint16_t y;
  uint16_t z;
} lis3_data_t;

// initialize LIS3DH sensor
void LIS3_init(int operation_mode);

uint16_t LIS3_read_axes(uint8_t reg_l, uint8_t reg_h);

lis3_data_t LIS3_read_data();

bool LIS3_not_moving(lis3_data_t curr_data);

#endif //LIS3_H
