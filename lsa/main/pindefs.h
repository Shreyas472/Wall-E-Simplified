#ifndef PINDEFS_H
#define PINDEFS_H

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

#define LSA_NUM_SENSORS 5

#define LSA_PIN_0 4
#define LSA_PIN_1 5
#define LSA_PIN_2 6
#define LSA_PIN_3 7
#define LSA_PIN_4 8

extern const int LSA_PINS[LSA_NUM_SENSORS];

#endif
