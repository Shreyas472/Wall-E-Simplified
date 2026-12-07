#include <math.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "mpu6050.h"

static const char *TAG = "MPU6050";

void app_main(void)
{
    mpu6050_init();
    ESP_LOGI(TAG, "Tilt the board to see roll, pitch and orientation");

    float accel[3];

    while (1) {
        mpu6050_read_accel(accel);

        float roll = atan2f(accel[1], accel[2]) * RAD_TO_DEG;
        float pitch = atan2f(-accel[0], sqrtf(accel[1] * accel[1] + accel[2] * accel[2])) * RAD_TO_DEG;

        ESP_LOGI(TAG, "Roll: %6.1f deg | Pitch: %6.1f deg | %s",
                 roll, pitch, mpu6050_tilt_state(roll, pitch, accel[2]));

        vTaskDelay(pdMS_TO_TICKS(250));
    }
}
