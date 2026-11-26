#include "lvgl.h"
#include "bsp/esp-bsp.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ui.h"

static void eez_ui_task(void *arg)
{
    (void)arg;

    while (1) {
        bsp_display_lock(-1);
        ui_tick();
        bsp_display_unlock();
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void app_main(void)
{

    bsp_display_cfg_t cfg = {
        .lv_adapter_cfg = ESP_LV_ADAPTER_DEFAULT_CONFIG(),
        .rotation = ESP_LV_ADAPTER_ROTATE_90,
        .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL,
        .touch_flags = {
            .swap_xy = 1,
            .mirror_x = 0,
            .mirror_y = 0
        }};
    bsp_display_start_with_config(&cfg);
    bsp_display_backlight_on();

    bsp_display_lock(-1);
    ui_init();
    bsp_display_unlock();

    xTaskCreate(eez_ui_task, "eez_ui", 4096, NULL, 5, NULL);
}
