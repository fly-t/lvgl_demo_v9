#pragma once

#include "esp_err.h"
#include "esp_netif.h"
#include "esp_wifi.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Call once from a task before other APIs. Initializes STA and starts
 * connection asynchronously. SSID: 1..32 bytes, or empty with empty password
 * for scan-only startup; password: empty or 8..63 bytes
 * (WPA2/ WPA3 personal). Credentials stay in RAM in the Wi-Fi stack. No network
 * wait is performed, but C6 initialization can block; do not call from the LVGL
 * loop/event handler. Initialization failure requires reboot before another
 * start attempt. */
esp_err_t wifi_c6_start(const char *ssid, const char *password);
/* Empty SSID and password in start() enable scan-only STA operation.
 * Switch credentials at runtime. Blocks until old STA stops, then starts an
 * asynchronous connection. Use a worker task, not LVGL or an event handler.
 * Credentials are RAM-only; an initialization/switch failure requires reboot. */
esp_err_t wifi_c6_connect_to(const char *ssid, const char *password);
/* Reconnect using the latest configured credentials; resets the retry budget.
 */
esp_err_t wifi_c6_connect(void);
/* Stops automatic reconnect without stopping the SDIO transport. */
esp_err_t wifi_c6_disconnect(void);
/* Returns ESP_ERR_INVALID_STATE until an IPv4 address has been acquired. */
esp_err_t wifi_c6_get_ip_info(esp_netif_ip_info_t *info);
/* Copy the currently connected SSID; returns ESP_ERR_INVALID_STATE when offline. */
esp_err_t wifi_c6_get_connected_ssid(char *ssid, size_t capacity);

/* Blocking scan; call from a worker task, never from LVGL or an event handler.
 * Start Wi-Fi first. Rejected while connecting or another scan is running.
 * records has capacity entries; count receives entries copied, total receives
 * all APs found (may exceed capacity). Outputs are zero on failure.
 * Connection control is rejected during scanning. Scans may increase latency.
 * Use this API exclusively for scans so the driver's AP list has one owner. */
esp_err_t wifi_c6_scan(wifi_ap_record_t *records, uint16_t capacity,
                       uint16_t *count, uint16_t *total);

void wifi_start(void);
#ifdef __cplusplus
}
#endif
