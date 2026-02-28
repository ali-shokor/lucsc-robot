#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "motor_driver.h"

#define TAG "MAIN"
#define TEST_SPEED 200
#define DELAY_MS 3000

void app_main(void)
{
    ESP_LOGI(TAG, "Starting Motor Test...");

    motor_init();

    while (1)
    {
        move_forward(TEST_SPEED);
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        move_backward(TEST_SPEED);
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        turn_left(TEST_SPEED);
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        turn_right(TEST_SPEED);
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        spin_left(TEST_SPEED);
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        spin_right(TEST_SPEED);
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        stop_motors();
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));
    }
}
