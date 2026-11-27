#include "actions.h"

#include "esp_log.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "wifi_c6.h"

namespace {

constexpr uint16_t kMaxWifiResults = 32;
constexpr const char *kTag = "wifi_scan";

void scan_task(void *)
{
    wifi_ap_record_t records[kMaxWifiResults] = {};
    uint16_t count = 0;
    uint16_t total = 0;

    ESP_LOGI(kTag, "Starting Wi-Fi scan");
    esp_err_t err = wifi_c6_scan(records, kMaxWifiResults, &count, &total);
    if (err != ESP_OK) {
        ESP_LOGE(kTag, "Wi-Fi scan failed: %s", esp_err_to_name(err));
        vTaskDelete(nullptr);
        return;
    }

    ESP_LOGI(kTag, "Scan complete: %u network(s) found, %u printed",
             total, count);
    for (uint16_t i = 0; i < count; ++i) {
        const wifi_ap_record_t &ap = records[i];
        char ssid[sizeof(ap.ssid) + 1] = {};
        memcpy(ssid, ap.ssid, sizeof(ap.ssid));
        ESP_LOGI(kTag, "[%u] SSID=\"%s\", RSSI=%d dBm, channel=%u, auth=%u",
                 i + 1, ssid[0] ? ssid : "<hidden>", ap.rssi,
                 ap.primary, ap.authmode);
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
