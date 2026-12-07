# LED Matrix (MAX7219) Example

This repository demonstrates how to display letters on an 8x8 LED matrix using the ESP-IDF framework.

## Overview

The 8x8 LED matrix is driven by a MAX7219 controller over SPI. The ESP32-S3 sends the LED pattern to the MAX7219, which keeps the LEDs lit while the program moves on to other tasks. This example displays the letters S, R and A one after another.

## Components Used

- ESP32-S3 Development Board (SRA board)
- 8x8 LED Matrix with MAX7219 driver

## How It Works

1. **SPI Initialization:** The SPI bus is started and the MAX7219 is added as an SPI device. The LOAD pin is configured as a normal output pin.
2. **Display Configuration:** The MAX7219 is set to normal mode with all 8 columns enabled and brightness level 4.
3. **Drawing:** Each letter is an 8x8 pattern. The program copies the pattern into the framebuffer, one LED at a time.
4. **Displaying:** The framebuffer is converted to the column layout used by the board and sent to the MAX7219 over SPI.
5. **Looping:** The letters S, R and A are shown one every second, then the sequence repeats forever.

## Example Code

### `main.c`
```c
#include "led_matrix.h"

void app_main(void)
{
    // Start the SPI bus and the MAX7219 LED driver.
    ESP_ERROR_CHECK(led_matrix_init());
    printf("Displaying letters S, R, A on 8x8 LED Matrix\n");

    // Show one letter every second, then repeat forever.
    while (1) {
        display_pattern(letterS);
        printf("Displaying S\n");
        vTaskDelay(pdMS_TO_TICKS(1000));

        display_pattern(letterR);
        printf("Displaying R\n");
        vTaskDelay(pdMS_TO_TICKS(1000));

        display_pattern(letterA);
        printf("Displaying A\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
```

## Expected Output

The serial monitor prints the letter being displayed:
```
Displaying letters S, R, A on 8x8 LED Matrix
Displaying S
Displaying R
Displaying A
Displaying S
...
```

At the same time, the LED matrix shows S, then R, then A, and repeats.

## Requirements

- ESP-IDF installed and configured
- ESP32-S3 board (SRA board)
- 8x8 LED matrix with MAX7219 driver

## Building and Flashing

```bash
idf.py build
idf.py -p (PORT) flash
idf.py -p (PORT) monitor
```

Replace `(PORT)` with the actual serial port of your device.

## Notes

- Each letter is an 8x8 pattern stored in `led_matrix.h`. A `1` means LED on and a `0` means LED off.
- The letter patterns can be edited in `led_matrix.h` to display different characters.
- The board uses GPIO 18 for CLK, GPIO 16 for DIN and GPIO 17 for LOAD.
- Brightness can be changed with `led_matrix_set_brightness()` from 0 (dim) to 15 (bright).

## References

- [ESP-IDF Documentation - SPI Master](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/peripherals/spi_master.html)
- [MAX7219 Datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max7219-max7221.pdf)
- [IDF Examples - SPI Master](https://github.com/espressif/esp-idf/tree/master/examples/peripherals/spi_master)
