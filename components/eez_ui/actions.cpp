#include "actions.h"
#include "screens.h"

#include <cstring>
#include <new>

#include "esp_log.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lvgl.h"
#include "wifi_c6.h"

namespace {

constexpr uint16_t kMaxWifiResults = 32;
constexpr const char *kTag = "wifi_scan";

struct ScanResults {
    esp_err_t error;
    uint16_t count;
    wifi_ap_record_t records[kMaxWifiResults];
};

void append_scan_results(void *user_data)
{
    auto *result = static_cast<ScanResults *>(user_data);
    if (!result || !objects.panel_wifi_item_list || !objects.btn_wlan_item) {
        delete result;
        return;
    }

    lv_obj_t *list = objects.panel_wifi_item_list;
    lv_obj_t *template_button = objects.btn_wlan_item;
    uint32_t child_count = lv_obj_get_child_count(list);
    int32_t insert_index = child_count;

    // Remove dynamic scan rows from the previous refresh, preserving the
    // generated template row and its divider.
    for (int32_t i = static_cast<int32_t>(child_count) - 1; i >= 0; --i) {
        lv_obj_t *child = lv_obj_get_child(list, i);
        if (child != template_button && child != objects.obj8) {
            lv_obj_delete(child);
        }
    }

    child_count = lv_obj_get_child_count(list);
    for (uint32_t i = 0; i < child_count; ++i) {
        if (lv_obj_get_child(list, i) == template_button) {
            insert_index = static_cast<int32_t>(i) + 1;
        } else if (lv_obj_get_child(list, i) == objects.obj8) {
            insert_index = static_cast<int32_t>(i);
        }
    }

    for (uint16_t i = 0; i < result->count; ++i) {
        const wifi_ap_record_t &ap = result->records[i];
        char ssid[sizeof(ap.ssid) + 1] = {};
        std::memcpy(ssid, ap.ssid, sizeof(ap.ssid));
        if (ssid[0] == '\0') {
            std::strcpy(ssid, "<hidden>");
        }

        lv_obj_t *button = lv_button_create(list);
        if (!button) {
            continue;
        }
        lv_obj_set_size(button,
                        lv_obj_get_width(template_button),
                        lv_obj_get_height(template_button));
        lv_obj_set_style_shadow_opa(button, 0, LV_PART_MAIN);
        lv_obj_set_style_radius(button,
                                lv_obj_get_style_radius(template_button, LV_PART_MAIN),
                                LV_PART_MAIN);
        lv_obj_set_style_text_color(button,
                                    lv_obj_get_style_text_color(template_button, LV_PART_MAIN),
                                    LV_PART_MAIN);
        lv_obj_set_style_bg_color(button,
                                  lv_obj_get_style_bg_color(template_button, LV_PART_MAIN),
                                  LV_PART_MAIN);
        lv_obj_set_style_layout(button, LV_LAYOUT_FLEX, LV_PART_MAIN);
        lv_obj_set_style_flex_flow(button, LV_FLEX_FLOW_ROW, LV_PART_MAIN);
        lv_obj_set_style_flex_track_place(button, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN);
        lv_obj_move_to_index(button, insert_index++);

        lv_obj_t *label = lv_label_create(button);
        lv_label_set_text_fmt(label, "  %s", ssid);
    }
    delete result;
}

void scan_task(void *)
{
    auto *result = new (std::nothrow) ScanResults{};
    if (!result) {
        ESP_LOGE(kTag, "Unable to allocate scan results");
        vTaskDelete(nullptr);
        return;
    }
    uint16_t total = 0;

    ESP_LOGI(kTag, "Starting Wi-Fi scan");
    result->error = wifi_c6_scan(result->records, kMaxWifiResults,
                                 &result->count, &total);
    if (result->error != ESP_OK) {
        ESP_LOGE(kTag, "Wi-Fi scan failed: %s", esp_err_to_name(result->error));
        delete result;
        vTaskDelete(nullptr);
        return;
    }

    ESP_LOGI(kTag, "Scan complete: %u network(s) found, %u printed",
             total, result->count);
    for (uint16_t i = 0; i < result->count; ++i) {
        const wifi_ap_record_t &ap = result->records[i];
        char ssid[sizeof(ap.ssid) + 1] = {};
        memcpy(ssid, ap.ssid, sizeof(ap.ssid));
        ESP_LOGI(kTag, "[%u] SSID=\"%s\"",
                 i + 1, ssid[0] ? ssid : "<hidden>");
    }

    if (lv_async_call(append_scan_results, result) != LV_RESULT_OK) {
        delete result;
    }

    vTaskDelete(nullptr);
}

} // namespace

void action_btn_refresh_wifi_clicked(lv_event_t *e)
{
    (void)e;
    if (xTaskCreate(scan_task, "wifi_scan", 6144, nullptr, 5, nullptr) != pdPASS) {
        ESP_LOGE(kTag, "Unable to create Wi-Fi scan task");
    }
}
