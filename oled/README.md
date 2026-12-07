# OLED Display Example

This repository demonstrates how to display text on a 128x64 OLED display using the ESP-IDF framework.

## Overview

The OLED display uses the SSD1306 controller and talks to the ESP32-S3 over I2C. The program initializes the display, clears the screen and writes three lines of text.

## Components Used

- ESP32-S3 Development Board (SRA board)
- 128x64 OLED Display (SSD1306)

## How It Works

1. **I2C Initialization:** The I2C master bus is created on the SRA board pins and the OLED is added as a device at address `0x3C`.
2. **Display Initialization:** A sequence of SSD1306 commands turns the display on and configures its contrast, scan direction and charge pump.
3. **Clearing:** All eight pages of the display are filled with zeros.
4. **Writing Text:** Each character is taken from a 5x7 font and written to the display at a chosen page and column.

## Example Code

### `main/main.c`
```c
void app_main(void)
{
    ESP_ERROR_CHECK(oled_init());
    oled_clear();
    ESP_LOGI(TAG, "OLED initialized successfully");

    oled_display_string(0, 0, "HELLO");
    oled_display_string(2, 0, "OLED DISPLAY");
    oled_display_string(4, 0, "128X64 PIXELS");

    ESP_LOGI(TAG, "String displayed");
}
```

`oled_init()` lives in `main/oled.c` and handles both the I2C bus and the display setup, so `app_main()` only calls the functions declared in `main/oled.h`.

## Explanation of Key Functions

### `oled_init()`
This function creates the I2C master bus on GPIO 21 (SCL) and GPIO 14 (SDA), adds the OLED as a device with a 400 kHz clock, then sends the startup command sequence: display off, memory addressing mode, contrast, segment remap, multiplex ratio, charge pump on, and finally display on.

### `oled_write_cmd(uint8_t cmd)`
This function sends one command byte to the OLED. The `0x00` prefix tells the SSD1306 that the next byte is a command.

### `oled_write_data(const uint8_t *data, size_t len)`
This function sends pixel data to the OLED. The `0x40` prefix tells the SSD1306 that the following bytes are display data.

### `oled_clear()`
This function writes zeros to all eight pages so the screen starts blank.

### `oled_display_string(uint8_t page, uint8_t col, const char *str)`
This function sets the page and column, then writes each character from the 5x7 font followed by one empty column.

## Expected Output

The serial monitor prints:
```
I (xxx) OLED: I2C initialized successfully
I (xxx) OLED: OLED initialized successfully
I (xxx) OLED: String displayed
```

The OLED shows:
```
HELLO

OLED DISPLAY

128X64 PIXELS
```

## Requirements

- ESP-IDF installed and configured
- ESP32-S3 board (SRA board)
- 128x64 SSD1306 OLED display

## Building and Flashing

```bash
idf.py build
idf.py -p (PORT) flash
idf.py -p (PORT) monitor
```

Replace `(PORT)` with the actual serial port of your device.

## Notes

- The OLED uses I2C address `0x3C`. Some modules use `0x3D`; change `OLED_I2C_ADDRESS` in `main/oled.c` if yours does.
- The SRA board connects SCL to GPIO 21 and SDA to GPIO 14.
- The font table supports uppercase letters, digits and punctuation only.

## References

- [ESP-IDF Documentation - I2C](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/peripherals/i2c.html)
- [SSD1306 Datasheet](https://cdn-shop.adafruit.com/datasheets/SSD1306.pdf)
- [IDF Examples - I2C](https://github.com/espressif/esp-idf/tree/master/examples/peripherals/i2c)
