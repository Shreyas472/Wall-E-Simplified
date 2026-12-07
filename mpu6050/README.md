# MPU6050 Tilt Sensor Example

This repository demonstrates how to read an MPU6050 accelerometer and turn the readings into roll, pitch and an orientation label using the ESP-IDF framework.

## Overview

The MPU6050 is a 6-axis motion tracking device with a 3-axis accelerometer and a 3-axis gyroscope. This example uses the accelerometer to measure the direction of gravity, calculates the roll and pitch angles, and reports which way the board is tilted.

## Components Used

- ESP32-S3 Development Board (SRA board)
- MPU6050 Sensor

## How It Works

1. **I2C Initialization:** The I2C master bus is created on the SRA board pins and the MPU6050 is added as a device at address `0x68`.
2. **Sensor Wake-up:** The `WHO_AM_I` register is read to confirm the sensor is present, then the sleep bit in `PWR_MGMT_1` is cleared.
3. **Reading Acceleration:** Six bytes are read from the accelerometer registers, giving the X, Y and Z values as signed 16-bit numbers.
4. **Converting to g:** Each raw value is divided by `16384`, the scale for the default +-2g range.
5. **Computing Angles:** Roll and pitch are calculated from the gravity vector using `atan2f`.
6. **Classifying Tilt:** The angles are compared against a 10 degree threshold to report LEVEL, TILTED LEFT/RIGHT, TILTED FORWARD/BACK, or UPSIDE DOWN.

## Example Code

### `main/main.c`
```c
void app_main(void)
{
    mpu6050_init();
    ESP_LOGI(TAG, "Tilt the board to see roll, pitch and orientation");

    float accel[3];

    while (1) {
        mpu6050_read_accel(accel);

        float roll = atan2f(accel[1], accel[2]) * RAD_TO_DEG;
        float pitch = atan2f(-accel[0], sqrtf(accel[1] * accel[1] + accel[2] * accel[2])) * RAD_TO_DEG;

        ESP_LOGI(TAG, "Roll: %6.1f deg | Pitch: %6.1f deg | %s",
                 roll, pitch, mpu6050_tilt_state(roll, pitch, accel[2]));

        vTaskDelay(pdMS_TO_TICKS(250));
    }
}
```

## Explanation of Key Functions

### `mpu6050_init()`
This function creates the I2C master bus on GPIO 21 (SCL) and GPIO 14 (SDA), adds the MPU6050 as a device, checks `WHO_AM_I`, and writes `0x00` to `PWR_MGMT_1` to wake the sensor from sleep mode.

### `mpu6050_read_accel(float accel[3])`
This function reads the six accelerometer bytes starting at register `0x3B`, combines each high and low byte into a signed 16-bit value, and converts the three axes to units of g.

### `mpu6050_tilt_state(float roll, float pitch, float az)` in mpu6050.c
This function returns a text label for the current orientation:
- `UPSIDE DOWN` when the Z axis points down.
- `LEVEL` when both angles are within 10 degrees.
- Otherwise the larger angle decides between left/right and forward/back tilt.

## Expected Output

The serial monitor prints the angles and orientation about four times per second:
```
I (xxx) MPU6050: WHO_AM_I = 0x68
I (xxx) MPU6050: Tilt the board to see roll, pitch and orientation
I (xxx) MPU6050: Roll:    1.2 deg | Pitch:   -0.8 deg | LEVEL
I (xxx) MPU6050: Roll:  -18.4 deg | Pitch:    3.1 deg | TILTED RIGHT
I (xxx) MPU6050: Roll:    2.0 deg | Pitch:   22.7 deg | TILTED FORWARD
I (xxx) MPU6050: Roll:    0.5 deg | Pitch:   -1.1 deg | LEVEL
...
```

## Requirements

- ESP-IDF installed and configured
- ESP32-S3 board (SRA board)
- MPU6050 sensor

## Building and Flashing

```bash
idf.py build
idf.py -p (PORT) flash
idf.py -p (PORT) monitor
```

Replace `(PORT)` with the actual serial port of your device.

## Notes

- The MPU6050 uses I2C address `0x68`. Some modules use `0x69`; change `MPU6050_ADDRESS` if yours does.
- The SRA board connects SCL to GPIO 21 and SDA to GPIO 14.
- The LEFT/RIGHT and FORWARD/BACK labels depend on how the sensor is mounted. Swap the signs in `tilt_state()` if your board is rotated.
- This example uses only the accelerometer. It is stable at rest, but it reacts to movement; a gyroscope-based complementary filter would make it smoother.

## References

- [ESP-IDF Documentation - I2C](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/peripherals/i2c.html)
- [MPU6050 Datasheet](https://cdn.sparkfun.com/datasheets/Sensors/Accelerometers/RM-MPU-6000A.pdf)
- [MPU6050 Tutorial](https://controllerstech.com/esp32-4-how-to-use-i2c-part2/)
- [IDF Examples - I2C](https://github.com/espressif/esp-idf/tree/master/examples/peripherals/i2c)
