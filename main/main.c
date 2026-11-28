#include "lvgl.h"
#include "bsp/esp-bsp.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ui.h"
#include "wifi_c6.h"
#include "esp_log.h"
#include "esp_app_desc.h"

static const char *TAG = "app";

static void wifi_start_task(void *arg)
{
    (void)arg;
    esp_err_t err = wifi_c6_start("", "");
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Wi-Fi startup failed: %s", esp_err_to_name(err));
    }
    vTaskDelete(NULL);
}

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
    const esp_app_desc_t *app_desc = esp_app_get_description();
    ESP_LOGI(TAG, "Firmware version: %s", app_desc->version);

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

    // Start Wi-Fi in a worker task; initialization can block on the C6 SDIO link.
    if (xTaskCreate(wifi_start_task, "wifi_start", 6144, NULL, 5, NULL) != pdPASS) {
        ESP_LOGE(TAG, "Unable to create Wi-Fi startup task");
    }

    bsp_display_lock(-1);
    ui_init();
    bsp_display_unlock();

    xTaskCreate(eez_ui_task, "eez_ui", 4096, NULL, 5, NULL);
}
