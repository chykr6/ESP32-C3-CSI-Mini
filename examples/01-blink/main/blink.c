#include "board.h"
#include "esp_check.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void)
{
    ESP_ERROR_CHECK(gpio_set_direction(BOARD_LED_GPIO, GPIO_MODE_OUTPUT));
    int level = BOARD_LED_ON;
    while (true) {
        ESP_ERROR_CHECK(gpio_set_level(BOARD_LED_GPIO, level));
        ESP_LOGI("blink", "D1 %s", level == BOARD_LED_ON ? "on" : "off");
        level = !level;
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
