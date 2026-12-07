# ESP-IDF PWM Motor Control Example

This repository demonstrates how to control a motor using PWM (Pulse Width Modulation) with the ESP-IDF framework.

## Overview

The ESP32-S3's MCPWM (Motor Control Pulse Width Modulation) module is used to generate PWM signals that control the speed and direction of a motor. Each motor uses two PWM pins: one for forward and one for backward.

## Components Used

- ESP32-S3 Development Board (SRA board)
- Motor Driver
- DC Motor

## How It Works

1. **GPIO Initialization:** Each motor pin is assigned to an MCPWM generator, and the timer, operator and comparators are created.
2. **PWM Configuration:** The MCPWM timers are enabled and started with a frequency of 1000 Hz and a duty cycle of 0% initially.
3. **Motor Control:** Functions are implemented to control the motor's speed and direction by adjusting the PWM duty cycle.

## Example Code

### `main.c`
```c
#include <stdio.h>
#include "pwm.h"

void app_main(void)
{
    initialize_pwm_gpio_pins();
    pwm_gpio_configuration();

    while (1)
    {
        for (float i = 10.0; i < 80.0; i += 5.0)
        {
            pwm_motor_forward(i);
            vTaskDelay(500 / portTICK_PERIOD_MS);
        }
        for (float i = 10.0; i < 80.0; i += 5.0)
        {
            pwm_motor_backward(i);
            vTaskDelay(500 / portTICK_PERIOD_MS);
        }
    }
}
```

## Explanation of Key Functions

### `initialize_pwm_gpio_pins()`
This function creates the MCPWM objects for both motors:
- **Timer:** generates the PWM time base.
- **Operator:** connects the timer to the comparators and generators.
- **Comparators:** decide when the output switches off in each period.
- **Generators:** drive the four motor pins.

### `pwm_gpio_configuration()`
This function enables and starts the MCPWM timers. The PWM frequency is 1000 Hz, set by a 1 MHz timer resolution and a period of 1000 ticks.

### `pwm_motor_forward(float duty_cycle)` in pwm.c
This function sets the PWM signals to move the motor forward:
- `mcpwm_generator_set_force_level(motor_genb[i], 0, true);` → holds one side of the H-bridge low.
- `mcpwm_generator_set_force_level(motor_gena[i], -1, true);` → lets the other side output PWM.
- `mcpwm_comparator_set_compare_value(...)` → sets the duty cycle for the motor speed.

### `pwm_motor_backward(float duty_cycle)`
This function sets the PWM signals to move the motor backward by applying the duty cycle to the opposite outputs.

## Expected Output

The motor speed gradually increases forward from 10% to 75% duty cycle, then reverses with the same pattern:
```
Motor moving forward at 10% duty cycle
Motor moving forward at 15% duty cycle
...
Motor moving forward at 75% duty cycle
Motor moving backward at 10% duty cycle
Motor moving backward at 15% duty cycle
...
Motor moving backward at 75% duty cycle
```

The program does not print these lines itself; they describe what the motor does on the bench.

## Requirements

- ESP-IDF installed and configured
- ESP32-S3 board (SRA board)
- Motor Driver
- DC Motor

## Building and Flashing

```bash
idf.py build
idf.py -p (PORT) flash
idf.py -p (PORT) monitor
```

Replace `(PORT)` with the actual serial port of your device.

## Notes

- The motor driver pins on the SRA board are GPIO 13, 12, 11 and 10.
- The duty cycle ranges from 0% (stop) to 100% (full speed).
- The example sweeps forward and backward between 10% and 75% duty cycle.

## References

- [ESP-IDF Documentation - MCPWM](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/peripherals/mcpwm.html)
- [IDF Examples - MCPWM](https://github.com/espressif/esp-idf/tree/master/examples/peripherals/mcpwm)
