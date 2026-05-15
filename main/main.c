#include "display_init.h"
#include "ui.h"
#include "touch.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void)
{
    ESP_LOGI("main", "Start");
    lv_display_t *disp = display_init();
    if (!disp) {
        ESP_LOGE("main", "Display init failed");
        while (1) vTaskDelay(pdMS_TO_TICKS(1000));
    }
    touch_init();
    ui_create_start_screen();

    while (1) {
        ui_handle_touch();
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}