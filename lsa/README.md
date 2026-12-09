# Line Sensor Array (LSA) Example

This repository demonstrates how to read analog values from a 5-sensor IR line sensor array using the ESP-IDF framework.

## Overview

The Line Sensor Array (LSA) consists of five infrared (IR) sensors that provide analog readings based on reflectivity. These readings can be used for applications such as line following robots.

## Components Used

- ESP32-S3 Development Board (SRA board)
- 5-Channel IR Line Sensor Array

## How It Works

1. **Configuration:** The ADC unit is created and each LSA GPIO is converted into its ADC channel. All five channels are configured for 12-bit readings.
2. **Reading Values:** The ESP32-S3 reads the analog value from each sensor in a loop.
3. **Output:** The values are printed to the serial monitor.

## Example Code

### `main.c`
```c
#include "lsa.h"

void app_main(void)
{
    lsa_configuration();
    while(1) {
        for(int i = 0; i < 5; i++) {
            printf("%d: ", i);
            printf("%d ", lsa_read(i));
        }
        printf("\n");
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}
```

## Explanation of Key Functions

### `lsa_configuration()`
This function sets up the ADC for all five sensors. It creates a oneshot ADC unit on `ADC_UNIT_1` and prepares a channel configuration with 12-bit resolution and 12 dB attenuation, which gives the full 0 to 4095 range. It then loops over `LSA_PINS`, converts each GPIO number to an ADC channel with `adc_oneshot_io_to_channel()`, and configures that channel.

### `lsa_read(int i)`
This function reads sensor `i`. It calls `adc_oneshot_read()` for the matching ADC channel, stores the result and returns the raw value from 0 to 4095.

### Sensor pins in `pindefs.h`
The five sensor pins are defined as `LSA_PIN_0` to `LSA_PIN_4` (GPIO 4 to 8), along with `LSA_NUM_SENSORS`. The `LSA_PINS` array in `lsa.c` collects them so the configuration loop and the read function can work with an index instead of a separate variable per sensor.

## Expected Output

The ESP32-S3 will print the sensor readings continuously:
```
0: 1234 1: 1100 2: 980 3: 1400 4: 1200
0: 1250 1: 1120 2: 990 3: 1380 4: 1225
...
```

## Requirements

- ESP-IDF installed and configured
- An ESP32-S3 board (SRA board)
- IR Line Sensor Array

## Building and Flashing

```bash
idf.py build
idf.py -p (PORT) flash
idf.py -p (PORT) monitor
```

Replace `(PORT)` with the actual serial port of your device.

## Notes

- The LSA sensors are connected to GPIO 4, 5, 6, 7 and 8 on the SRA board.
- The sensors return different values based on the surface reflectivity.
- Higher values indicate more reflectivity (lighter surfaces), and lower values indicate less reflectivity (darker surfaces).
- The readings are raw 12-bit ADC values, from 0 to 4095.

## References

- [ESP-IDF Documentation - ADC](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/peripherals/adc/index.html)
- [IDF Examples](https://github.com/espressif/esp-idf/tree/master/examples/peripherals/adc)
