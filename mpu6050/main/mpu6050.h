#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>
#include "driver/i2c_master.h"

#define I2C_MASTER_SCL_IO   21
#define I2C_MASTER_SDA_IO   14
#define I2C_MASTER_NUM      I2C_NUM_0
#define I2C_MASTER_FREQ_HZ  100000
#define MPU6050_ADDRESS     0x68

#define MPU6050_REG_PWR_MGMT_1    0x6B
#define MPU6050_REG_WHO_AM_I      0x75
#define MPU6050_REG_ACCEL_XOUT_H  0x3B

#define ACCEL_SCALE        16384.0f
#define RAD_TO_DEG         57.29578f
#define LEVEL_THRESHOLD    10.0f

void mpu6050_init(void);
void mpu6050_read_accel(float accel[3]);
const char *mpu6050_tilt_state(float roll, float pitch, float az);

#endif
