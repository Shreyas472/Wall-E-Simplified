# Wall-E Simplified

This repository is a beginner-friendly set of examples based on [SRA-VJTI's Wall-E project](https://github.com/SRA-VJTI/Wall-E). It is updated for **ESP-IDF v6.1.1** and the **SRA board (ESP32-S3)**, and presents the code in a simpler, easier-to-follow form for newcomers.

## Overview

Wall-E is a robotics project developed by SRA-VJTI that focuses on line-following and self-balancing capabilities. This simplified version keeps the core ideas but splits them into small, independent examples so that each peripheral can be learned and tested on its own. Every example is a standalone ESP-IDF project with its own `README.md`.

## Examples

| Example | Description |
|---|---|
| `led_matrix` | Display letters on an 8x8 MAX7219 LED matrix |
| `lsa` | Read the 5-channel line sensor array |
| `pwm motors` | Control motor speed and direction with MCPWM |
| `oled` | Show text on a 128x64 SSD1306 OLED |
| `mpu6050` | Read tilt and orientation from the MPU6050 |
| `web_server` | Run an HTTP form server over Wi-Fi |
| `esp_error_check` | Learn the `ESP_ERROR_CHECK` macro |

## Features

- **Readable Codebase:** Each example is small, focused and easy to follow.
- **ESP32-S3 / SRA Board:** Pins and drivers match the current SRA board.
- **ESP-IDF v6.1.1:** Uses the current APIs, including ADC oneshot, MCPWM prelude, I2C master and SPI master.

## Getting Started

1. **Clone the repository:**

   ```bash
   git clone https://github.com/Shreyas472/Wall-E-Simplified.git
   cd Wall-E-Simplified
   ```

2. **Set up ESP-IDF v6.1.1:**

   Follow the [ESP-IDF get-started guide](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/get-started/index.html).

3. **Build and flash an example:**

   ```bash
   cd led_matrix
   idf.py set-target esp32s3
   idf.py build
   idf.py -p (PORT) flash monitor
   ```

   Replace `(PORT)` with the serial port of your board.

## Contributing

Contributions are welcome to further enhance the clarity and functionality of these examples. Please keep the code beginner-friendly and consistent with the existing structure.

## Acknowledgments

This project is based on the original [Wall-E repository by SRA-VJTI](https://github.com/SRA-VJTI/Wall-E). All credits for the foundational work go to their development team.
