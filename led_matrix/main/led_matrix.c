#include "led_matrix.h"

#include <string.h>

#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "led_matrix";

#define LED_MATRIX_SPI_HOST     SPI2_HOST
#define LED_MATRIX_SPI_CLOCK_HZ (1 * 1000 * 1000)

enum {
    MAX7219_REG_DIGIT0       = 0x01,
    MAX7219_REG_DECODE_MODE  = 0x09,
    MAX7219_REG_INTENSITY    = 0x0A,
    MAX7219_REG_SCAN_LIMIT   = 0x0B,
    MAX7219_REG_SHUTDOWN     = 0x0C,
    MAX7219_REG_DISPLAY_TEST = 0x0F,
};

static uint8_t framebuffer[LED_MATRIX_HEIGHT];
static spi_device_handle_t spi_device;

// Send one register/value pair to the MAX7219 and latch it.
static esp_err_t write_register(uint8_t reg, uint8_t value)
{
    uint8_t tx_data[2] = {reg, value};
    spi_transaction_t transaction = {
        .length = 16,
        .tx_buffer = tx_data,
    };

    esp_err_t err = gpio_set_level(LED_MATRIX_LOAD, 0);
    if (err != ESP_OK) {
        return err;
    }

    err = spi_device_polling_transmit(spi_device, &transaction);

    esp_err_t load_err = gpio_set_level(LED_MATRIX_LOAD, 1);
    if (err == ESP_OK) {
        err = load_err;
    }
    return err;
}

// Convert row-based pixels to the column bytes the MAX7219 expects.
static void logical_rows_to_board_columns(const uint8_t rows[LED_MATRIX_HEIGHT],
                                          uint8_t columns[LED_MATRIX_HEIGHT])
{
    memset(columns, 0, LED_MATRIX_HEIGHT);

    for (uint8_t y = 0; y < LED_MATRIX_HEIGHT; y++) {
        for (uint8_t x = 0; x < LED_MATRIX_WIDTH; x++) {
            bool on = rows[y] & (uint8_t)(1U << (LED_MATRIX_WIDTH - 1U - x));
            if (on) {
                columns[x] |= (uint8_t)(1U << (LED_MATRIX_HEIGHT - 1U - y));
            }
        }
    }
}

// Set up the LOAD pin, SPI bus and MAX7219 registers.
esp_err_t led_matrix_init(void)
{
    memset(framebuffer, 0, sizeof(framebuffer));

    gpio_config_t load_config = {
        .pin_bit_mask = (1ULL << LED_MATRIX_LOAD),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    esp_err_t err = gpio_config(&load_config);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to configure LOAD GPIO");
        return err;
    }
    gpio_set_level(LED_MATRIX_LOAD, 1);

    spi_bus_config_t bus_config = {
        .mosi_io_num = LED_MATRIX_DIN,
        .miso_io_num = -1,
        .sclk_io_num = LED_MATRIX_CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 2,
    };
    err = spi_bus_initialize(LED_MATRIX_SPI_HOST, &bus_config, SPI_DMA_DISABLED);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize SPI bus");
        return err;
    }

    spi_device_interface_config_t device_config = {
        .clock_speed_hz = LED_MATRIX_SPI_CLOCK_HZ,
        .mode = 0,
        .spics_io_num = -1,
        .queue_size = 1,
    };
    err = spi_bus_add_device(LED_MATRIX_SPI_HOST, &device_config, &spi_device);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to add SPI device");
        spi_bus_free(LED_MATRIX_SPI_HOST);
        return err;
    }

    err = write_register(MAX7219_REG_DISPLAY_TEST, 0x00);
    if (err == ESP_OK) err = write_register(MAX7219_REG_SCAN_LIMIT, 0x07);
    if (err == ESP_OK) err = write_register(MAX7219_REG_DECODE_MODE, 0x00);
    if (err == ESP_OK) err = write_register(MAX7219_REG_INTENSITY, 4);
    if (err == ESP_OK) err = write_register(MAX7219_REG_SHUTDOWN, 0x01);

    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize MAX7219");
        return err;
    }

    return led_matrix_clear();
}

// Set the display brightness from 0 to 15.
esp_err_t led_matrix_set_brightness(uint8_t level)
{
    if (level > 0x0F) {
        return ESP_ERR_INVALID_ARG;
    }
    return write_register(MAX7219_REG_INTENSITY, level);
}

// Set or clear one LED in the framebuffer.
esp_err_t led_matrix_set_pixel(uint8_t x, uint8_t y, bool on)
{
    if (x >= LED_MATRIX_WIDTH || y >= LED_MATRIX_HEIGHT) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t mask = (uint8_t)(1U << (LED_MATRIX_WIDTH - 1U - x));
    if (on) {
        framebuffer[y] |= mask;
    } else {
        framebuffer[y] &= (uint8_t)~mask;
    }
    return ESP_OK;
}

// Send the framebuffer to the MAX7219.
esp_err_t led_matrix_show(void)
{
    uint8_t columns[LED_MATRIX_HEIGHT];
    logical_rows_to_board_columns(framebuffer, columns);

    for (uint8_t col = 0; col < LED_MATRIX_WIDTH; col++) {
        esp_err_t err = write_register(MAX7219_REG_DIGIT0 + col, columns[col]);
        if (err != ESP_OK) {
            return err;
        }
    }
    return ESP_OK;
}

// Clear the framebuffer and turn all LEDs off.
esp_err_t led_matrix_clear(void)
{
    memset(framebuffer, 0, sizeof(framebuffer));
    return led_matrix_show();
}

// Draw one 8x8 pattern and show it on the matrix.
void display_pattern(const uint8_t pattern[LED_MATRIX_HEIGHT])
{
    ESP_ERROR_CHECK(led_matrix_clear());

    for (int row = 0; row < LED_MATRIX_HEIGHT; row++) {
        for (int col = 0; col < LED_MATRIX_WIDTH; col++) {
            bool state = (pattern[row] >> (LED_MATRIX_WIDTH - 1 - col)) & 0x01;
            if (state) {
                ESP_ERROR_CHECK(led_matrix_set_pixel(col, row, true));
            }
        }
    }

    ESP_ERROR_CHECK(led_matrix_show());
}
