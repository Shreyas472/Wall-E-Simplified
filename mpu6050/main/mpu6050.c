#include "mpu6050.h"

#include <math.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "MPU6050";

static i2c_master_bus_handle_t i2c_bus;
static i2c_master_dev_handle_t mpu_dev;

// Write one byte to an MPU6050 register.
static esp_err_t mpu6050_write_register(uint8_t reg, uint8_t value)
{
    uint8_t data[2] = {reg, value};
    return i2c_master_transmit(mpu_dev, data, sizeof(data), 1000);
}

// Read a sequence of bytes starting from an MPU6050 register.
static esp_err_t mpu6050_read_registers(uint8_t reg, uint8_t *data, size_t len)
{
    return i2c_master_transmit_receive(mpu_dev, &reg, 1, data, len, 1000);
}

// Initialize I2C, check the sensor ID, and wake the MPU6050.
void mpu6050_init(void)
{
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_MASTER_NUM,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &i2c_bus));

    i2c_device_config_t device_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = MPU6050_ADDRESS,
        .scl_speed_hz = I2C_MASTER_FREQ_HZ,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(i2c_bus, &device_config, &mpu_dev));

    uint8_t who_am_i = 0;
    ESP_ERROR_CHECK(mpu6050_read_registers(MPU6050_REG_WHO_AM_I, &who_am_i, 1));
    ESP_LOGI(TAG, "WHO_AM_I = 0x%02X", who_am_i);

    ESP_ERROR_CHECK(mpu6050_write_register(MPU6050_REG_PWR_MGMT_1, 0x00));
    vTaskDelay(pdMS_TO_TICKS(100));
}

// Read raw accelerometer data and convert it to g units.
void mpu6050_read_accel(float accel[3])
{
    uint8_t data[6];
    ESP_ERROR_CHECK(mpu6050_read_registers(MPU6050_REG_ACCEL_XOUT_H, data, sizeof(data)));

    int16_t ax = (int16_t)((data[0] << 8) | data[1]);
    int16_t ay = (int16_t)((data[2] << 8) | data[3]);
    int16_t az = (int16_t)((data[4] << 8) | data[5]);

    accel[0] = ax / ACCEL_SCALE;
    accel[1] = ay / ACCEL_SCALE;
    accel[2] = az / ACCEL_SCALE;
}

// Convert roll, pitch and Z acceleration into a tilt label.
const char *mpu6050_tilt_state(float roll, float pitch, float az)
{
    if (az < -0.5f) {
        return "UPSIDE DOWN";
    }
    if (fabsf(roll) < LEVEL_THRESHOLD && fabsf(pitch) < LEVEL_THRESHOLD) {
        return "LEVEL";
    }
    if (fabsf(roll) >= fabsf(pitch)) {
        return roll > 0 ? "TILTED LEFT" : "TILTED RIGHT";
    }
    return pitch > 0 ? "TILTED FORWARD" : "TILTED BACK";
}
