#include "esp_log.h"

#include "oled.h"

static const char *TAG = "OLED";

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
