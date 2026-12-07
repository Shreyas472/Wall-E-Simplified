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
