#pragma once

#include <stdint.h>

#include "esp_err.h"

esp_err_t oled_init(void);
void oled_clear(void);
void oled_display_string(uint8_t page, uint8_t col, const char *str);
