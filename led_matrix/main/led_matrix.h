#ifndef LED_MATRIX_H
#define LED_MATRIX_H

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"

//Pins connecting the ESP32-S3 to the MAX7219 LED driver
#define LED_MATRIX_CLK   18   // SPI clock
#define LED_MATRIX_DIN   16   // SPI data (MOSI)
#define LED_MATRIX_LOAD  17   // Latch / chip-select, controlled by software

//The matrix is 8 LEDs wide and 8 LEDs tall
#define LED_MATRIX_WIDTH  8
#define LED_MATRIX_HEIGHT 8
#define NUM_LEDS (LED_MATRIX_WIDTH * LED_MATRIX_HEIGHT)

/*
 * Letter drawings for S, R and A.
 *
 * Each letter is 8 rows tall and 8 columns wide.
 * A 1 means "LED on" and a 0 means "LED off".
 * The letters fill the whole 8x8 matrix when displayed.
 */
static const uint8_t letterS[8] = {
    0b00111100,
    0b01100110,
    0b01100000,
    0b00111100,
    0b00000110,
    0b00000110,
    0b01100110,
    0b00111100
};

static const uint8_t letterR[8] = {
    0b11111000,
    0b11001100,
    0b11001100,
    0b11111000,
    0b11110000,
    0b11011000,
    0b11001100,
    0b11000110
};

static const uint8_t letterA[8] = {
    0b00011000,
    0b00111100,
    0b01100110,
    0b01100110,
    0b01111110,
    0b01100110,
    0b01100110,
    0b01100110
};

//Functions used to control the matrix

// Set up the SPI bus, the MAX7219 driver, and clear the display.
esp_err_t led_matrix_init(void);

// Set LED brightness from 0 (dim) to 15 (bright).
esp_err_t led_matrix_set_brightness(uint8_t level);

// Turn one LED on or off at column x and row y (both from 0 to 7).
esp_err_t led_matrix_set_pixel(uint8_t x, uint8_t y, bool on);

// Send the current picture to the MAX7219 so it appears on the LEDs.
esp_err_t led_matrix_show(void);

// Turn all LEDs off.
esp_err_t led_matrix_clear(void);

// Draw one 8x8 letter on the matrix.
void display_pattern(const uint8_t pattern[LED_MATRIX_HEIGHT]);

#endif
