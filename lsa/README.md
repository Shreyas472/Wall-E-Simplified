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

### `lsa.c`
```c
#include "lsa.h"

const int LSA_PINS[LSA_NUM_SENSORS] = {LSA_PIN_0, LSA_PIN_1, LSA_PIN_2, LSA_PIN_3, LSA_PIN_4};

static adc_oneshot_unit_handle_t adc1_handle;
static adc_channel_t lsa_channels[LSA_NUM_SENSORS];
static int lsa_readings[LSA_NUM_SENSORS];

void lsa_configuration(void) {
    adc_oneshot_unit_init_cfg_t unit_config = {
        .unit_id = ADC_UNIT_1,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_config, &adc1_handle));

    adc_oneshot_chan_cfg_t channel_config = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_12,
    };

    for (int i = 0; i < LSA_NUM_SENSORS; i++) {
        adc_unit_t unit;
        ESP_ERROR_CHECK(adc_oneshot_io_to_channel(LSA_PINS[i], &unit, &lsa_channels[i]));
        ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, lsa_channels[i], &channel_config));
    }
}

int lsa_read(int i) {
    ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, lsa_channels[i], &lsa_readings[i]));
    return lsa_readings[i];
}
```

### `pindefs.h`
```c
#define LSA_NUM_SENSORS 5

#define LSA_PIN_0 4
#define LSA_PIN_1 5
#define LSA_PIN_2 6
#define LSA_PIN_3 7
#define LSA_PIN_4 8

extern const int LSA_PINS[LSA_NUM_SENSORS];
```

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
