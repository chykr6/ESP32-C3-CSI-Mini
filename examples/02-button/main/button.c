#include "board.h"
#include "esp_check.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void)
{
    // R6 pulls GPIO9 high when SW2 is open.
    ESP_ERROR_CHECK(gpio_set_direction(BOARD_BOOT_GPIO, GPIO_MODE_INPUT));
    int previous = -1;
    while (true) {
        int level = gpio_get_level(BOARD_BOOT_GPIO);
        vTaskDelay(pdMS_TO_TICKS(30));
        if (level != previous && level == gpio_get_level(BOARD_BOOT_GPIO)) {
            ESP_LOGI("button", "BOOT %s", level == BOARD_BOOT_PRESSED ? "pressed" : "released");
            previous = level;
        }
    }
}
