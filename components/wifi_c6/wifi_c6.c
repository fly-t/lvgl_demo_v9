#include "wifi_c6.h"

#include <stdbool.h>
#include <string.h>
#include "esp_event.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/event_groups.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "sdkconfig.h"

static const char *TAG = "wifi_c6";
static SemaphoreHandle_t s_lock;
static esp_netif_t *s_netif;
static bool s_started;
static bool s_want_connection;
static bool s_has_ip;
static unsigned s_retries;
static bool s_scanning;
static bool s_retry_after_scan;
static bool s_switching;
static bool s_has_config;
static char s_connected_ssid[33];
static char s_configured_ssid[33];
static char s_configured_password[64];
static EventGroupHandle_t s_events;
#define WIFI_STOPPED_BIT BIT0

static void connect_locked(void)
{
    esp_err_t err = esp_wifi_connect();
    if (err != ESP_OK) {
        s_want_connection = false;
        ESP_LOGE(TAG, "Connect request failed: %s", esp_err_to_name(err));
    }
}

static esp_err_t save_credentials(const char *ssid, const char *password)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open("wifi_c6", NVS_READWRITE, &handle);
    if (err == ESP_OK) {
        err = nvs_set_str(handle, "ssid", ssid);
        if (err == ESP_OK) err = nvs_set_str(handle, "password", password);
        if (err == ESP_OK) err = nvs_commit(handle);
        nvs_close(handle);
    }
    return err;
}

static void wifi_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    (void)arg;
    bool persist_credentials = false;
    char save_ssid[33] = {0};
    char save_password[64] = {0};
    xSemaphoreTake(s_lock, portMAX_DELAY);
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
        if (s_want_connection) {
            connect_locked();
        }
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        const wifi_event_sta_disconnected_t *event = data;
        s_has_ip = false;
        s_connected_ssid[0] = '\0';
        ESP_LOGW(TAG, "Disconnected, reason=%u", event->reason);
        if (s_scanning) {
            s_retry_after_scan = s_want_connection;
        } else if (s_want_connection && s_retries < CONFIG_WIFI_C6_MAX_RETRIES) {
            ++s_retries;
            ESP_LOGI(TAG, "Reconnect attempt %u/%u", s_retries,
                     (unsigned)CONFIG_WIFI_C6_MAX_RETRIES);
            connect_locked();
        } else if (s_want_connection) {
            s_want_connection = false;
            ESP_LOGW(TAG, "Retry limit reached; call wifi_c6_connect() to retry");
        }
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        const ip_event_got_ip_t *event = data;
        if (event->esp_netif == s_netif && s_want_connection) {
            s_has_ip = true;
            s_retries = 0;
            memcpy(s_connected_ssid, s_configured_ssid, sizeof(s_connected_ssid));
            memcpy(save_ssid, s_configured_ssid, sizeof(save_ssid));
            memcpy(save_password, s_configured_password, sizeof(save_password));
            persist_credentials = true;
            ESP_LOGI(TAG, "IPv4: " IPSTR, IP2STR(&event->ip_info.ip));
        }
    } else if ((base == IP_EVENT && id == IP_EVENT_STA_LOST_IP) ||
               (base == WIFI_EVENT && id == WIFI_EVENT_STA_STOP)) {
        s_has_ip = false;
        if (base == WIFI_EVENT && id == WIFI_EVENT_STA_STOP) {
            xEventGroupSetBits(s_events, WIFI_STOPPED_BIT);
        }
    }
    xSemaphoreGive(s_lock);
    if (persist_credentials) {
        esp_err_t save_err = save_credentials(save_ssid, save_password);
        if (save_err != ESP_OK) {
            ESP_LOGE(TAG, "Save Wi-Fi credentials failed: %s", esp_err_to_name(save_err));
        }
    }
}

esp_err_t wifi_c6_start(const char *ssid, const char *password)
{
    if (!ssid || !password) {
        return ESP_ERR_INVALID_ARG;
    }
    esp_err_t err = nvs_flash_init();
    /* Do not erase shared NVS automatically: it may hold other application data. */
    if (err != ESP_OK) {
        return err;
    }
    char saved_ssid[33] = {0};
    char saved_password[64] = {0};
    nvs_handle_t nvs_handle;
    if (nvs_open("wifi_c6", NVS_READONLY, &nvs_handle) == ESP_OK) {
        size_t saved_ssid_len = sizeof(saved_ssid);
        size_t saved_password_len = sizeof(saved_password);
        if (nvs_get_str(nvs_handle, "ssid", saved_ssid, &saved_ssid_len) != ESP_OK ||
            nvs_get_str(nvs_handle, "password", saved_password, &saved_password_len) != ESP_OK) {
            saved_ssid[0] = '\0';
            saved_password[0] = '\0';
        }
        nvs_close(nvs_handle);
    }
    if (saved_ssid[0]) {
        ssid = saved_ssid;
        password = saved_password;
        ESP_LOGI(TAG, "Using saved Wi-Fi credentials for SSID: %s", ssid);
    }
    size_t ssid_len = strlen(ssid);
    size_t password_len = strlen(password);
    if (ssid_len > 32 || (!ssid_len && password_len) || password_len > 63 ||
        (password_len > 0 && password_len < 8)) {
        return ESP_ERR_INVALID_ARG;
    }
    if (s_lock) {
        return ESP_ERR_INVALID_STATE;
    }
    s_lock = xSemaphoreCreateMutex();
    if (!s_lock) {
        return ESP_ERR_NO_MEM;
    }
    s_events = xEventGroupCreate();
    if (!s_events) {
        return ESP_ERR_NO_MEM;
    }

    bool wifi_initialized = false;
    esp_event_handler_instance_t wifi_handler = NULL;
    esp_event_handler_instance_t ip_handler = NULL;
    err = esp_netif_init();
    if (err != ESP_OK) {
        goto fail;
    }
    err = esp_event_loop_create_default();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
        goto fail;
    }
    s_netif = esp_netif_create_default_wifi_sta();
    if (!s_netif) {
        err = ESP_ERR_NO_MEM;
        goto fail;
    }
    wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
    err = esp_wifi_init(&init);
    if (err != ESP_OK) {
        goto fail;
    }
    wifi_initialized = true;
    err = esp_wifi_set_storage(WIFI_STORAGE_RAM);
    if (err != ESP_OK) {
        goto fail;
    }
    err = esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID,
                                              wifi_event, NULL, &wifi_handler);
    if (err != ESP_OK) {
        goto fail;
    }
    err = esp_event_handler_instance_register(IP_EVENT, ESP_EVENT_ANY_ID,
                                              wifi_event, NULL, &ip_handler);
    if (err != ESP_OK) {
        goto fail;
    }
    wifi_config_t config = {0};
    memcpy(config.sta.ssid, ssid, ssid_len);
    memcpy(config.sta.password, password, password_len);
    config.sta.threshold.authmode = password_len ? WIFI_AUTH_WPA2_PSK : WIFI_AUTH_OPEN;
    config.sta.pmf_cfg.capable = true;
    err = esp_wifi_set_mode(WIFI_MODE_STA);
    if (err != ESP_OK) {
        goto fail;
    }
    err = esp_wifi_set_config(WIFI_IF_STA, &config);
    if (err != ESP_OK) {
        goto fail;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    s_has_config = ssid_len > 0;
    s_want_connection = s_has_config;
    if (s_has_config) {
        memcpy(s_configured_ssid, ssid, ssid_len + 1);
        memcpy(s_configured_password, password, password_len + 1);
    }
    xSemaphoreGive(s_lock);
    err = esp_wifi_start();
    if (err != ESP_OK) {
        goto fail;
    }

    // 关闭 Wi-Fi 省电，降低通信延迟，代价是功耗增加
    esp_err_t ps_err = esp_wifi_set_ps(WIFI_PS_NONE);
    if (ps_err != ESP_OK) {
      ESP_LOGW(TAG, "Disable power save failed: %s", esp_err_to_name(ps_err));
    }
    
    xSemaphoreTake(s_lock, portMAX_DELAY);
    s_started = true;
    xSemaphoreGive(s_lock);
    ESP_LOGI(TAG, "C6 STA started over SDIO");
    return ESP_OK;

fail:
    xSemaphoreTake(s_lock, portMAX_DELAY);
    s_want_connection = false;
    s_has_ip = false;
    xSemaphoreGive(s_lock);
    if (wifi_handler) {
        esp_event_handler_instance_unregister(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_handler);
    }
    if (ip_handler) {
        esp_event_handler_instance_unregister(IP_EVENT, ESP_EVENT_ANY_ID, ip_handler);
    }
    if (wifi_initialized) {
        esp_wifi_stop();
        esp_wifi_deinit();
    }
    if (s_netif) {
        esp_netif_destroy_default_wifi(s_netif);
        s_netif = NULL;
    }
    ESP_LOGE(TAG, "Initialization failed: %s", esp_err_to_name(err));
    return err;
}

esp_err_t wifi_c6_connect(void)
{
    if (!s_lock) {
        return ESP_ERR_INVALID_STATE;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    esp_err_t err = ESP_ERR_INVALID_STATE;
    if (s_started && !s_scanning && !s_switching && s_has_config) {
        s_want_connection = true;
        s_retries = 0;
        err = s_has_ip ? ESP_OK : esp_wifi_connect();
    }
    xSemaphoreGive(s_lock);
    return err;
}

esp_err_t wifi_c6_disconnect(void)
{
    if (!s_lock) {
        return ESP_ERR_INVALID_STATE;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    esp_err_t err = ESP_ERR_INVALID_STATE;
    if (s_started && !s_scanning && !s_switching) {
        s_want_connection = false;
        s_has_ip = false;
        err = esp_wifi_disconnect();
    }
    xSemaphoreGive(s_lock);
    return err;
}

esp_err_t wifi_c6_get_ip_info(esp_netif_ip_info_t *info)
{
    if (!info) {
        return ESP_ERR_INVALID_ARG;
    }
    memset(info, 0, sizeof(*info));
    if (!s_lock) {
        return ESP_ERR_INVALID_STATE;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    esp_err_t err = s_has_ip ? esp_netif_get_ip_info(s_netif, info) : ESP_ERR_INVALID_STATE;
    xSemaphoreGive(s_lock);
    return err;
}

esp_err_t wifi_c6_get_connected_ssid(char *ssid, size_t capacity)
{
    if (!ssid || capacity ==0) {
        return ESP_ERR_INVALID_ARG;
    }
    ssid[0] = '\0';
    if (!s_lock) {
        return ESP_ERR_INVALID_STATE;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    esp_err_t err = s_connected_ssid[0] ? ESP_OK : ESP_ERR_INVALID_STATE;
    if (err == ESP_OK) {
        memcpy(ssid, s_connected_ssid, strlen(s_connected_ssid) + 1);
    }
    xSemaphoreGive(s_lock);
    return err;
}

esp_err_t wifi_c6_scan(wifi_ap_record_t *records, uint16_t capacity,
                       uint16_t *count, uint16_t *total)
{
    if (count) {
        *count = 0;
    }
    if (total) {
        *total = 0;
    }
    if (!records || !capacity || !count || !total || count == total) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!s_lock) {
        return ESP_ERR_INVALID_STATE;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    if (!s_started || s_scanning || s_switching || (s_want_connection && !s_has_ip)) {
        xSemaphoreGive(s_lock);
        return ESP_ERR_INVALID_STATE;
    }
    s_scanning = true;
    s_retry_after_scan = false;
    xSemaphoreGive(s_lock);

    // Do not hold the state mutex during a blocking scan: events must still run.
    uint16_t found = 0;
    uint16_t copied = capacity;
    esp_err_t err = esp_wifi_scan_start(NULL, true);
    if (err == ESP_OK) {
        err = esp_wifi_scan_get_ap_num(&found);
        if (err == ESP_OK && found > 0) {
            // Hosted 2.11.7 copies records but does not update the number argument.
            // Limit the request to the actual scan count, not buffer capacity.
            copied = found < capacity ? found : capacity;
            err = esp_wifi_scan_get_ap_records(&copied, records);
        } else if (err == ESP_OK) {
            copied = 0;
        }
    }
    // Also release results on an empty scan or a failed result-fetch RPC.
    esp_err_t clear_err = esp_wifi_clear_ap_list();
    if (clear_err != ESP_OK) {
        ESP_LOGW(TAG, "Clear scan results failed: %s", esp_err_to_name(clear_err));
        if (err == ESP_OK) {
            err = clear_err;
        }
    }
    if (err == ESP_OK) {
        *count = copied;
        *total = found;
    }

    xSemaphoreTake(s_lock, portMAX_DELAY);
    s_scanning = false;
    if (s_retry_after_scan && s_want_connection && !s_has_ip &&
        s_retries < CONFIG_WIFI_C6_MAX_RETRIES) {
        ++s_retries;
        connect_locked();
    }
    s_retry_after_scan = false;
    xSemaphoreGive(s_lock);
    return err;
}

esp_err_t wifi_c6_connect_to(const char *ssid, const char *password)
{
    if (!ssid || !password || !ssid[0] || strlen(ssid) > 32 ||
        strlen(password) > 63 || (password[0] && strlen(password) < 8)) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!s_lock) {
        return ESP_ERR_INVALID_STATE;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    if (!s_started || s_scanning || s_switching) {
        xSemaphoreGive(s_lock);
        return ESP_ERR_INVALID_STATE;
    }
    s_switching = true;
    s_want_connection = false;
    s_has_ip = false;
    s_connected_ssid[0] = '\0';
    xEventGroupClearBits(s_events, WIFI_STOPPED_BIT);
    xSemaphoreGive(s_lock);

    // Wait for STOP to drain old connection events before applying credentials.
    esp_err_t err = esp_wifi_stop();
    if (err == ESP_OK && !(xEventGroupWaitBits(s_events, WIFI_STOPPED_BIT,
            pdTRUE, pdFALSE, pdMS_TO_TICKS(5000)) & WIFI_STOPPED_BIT)) {
        err = ESP_ERR_TIMEOUT;
    }
    if (err != ESP_OK) {
        goto done;
    }
    wifi_config_t config = {0};
    memcpy(config.sta.ssid, ssid, strlen(ssid));
    memcpy(config.sta.password, password, strlen(password));
    config.sta.threshold.authmode = password[0] ? WIFI_AUTH_WPA2_PSK : WIFI_AUTH_OPEN;
    config.sta.pmf_cfg.capable = true;
    err = esp_wifi_set_config(WIFI_IF_STA, &config);
    // Erase the temporary password copy after the synchronous RPC completes.
    volatile unsigned char *wipe = (volatile unsigned char *)&config;
    for (size_t i = 0; i < sizeof(config); ++i) {
        wipe[i] = 0;
    }
    xSemaphoreTake(s_lock, portMAX_DELAY);
    s_has_config = err == ESP_OK;
    s_want_connection = s_has_config;
    s_retries = 0;
    if (s_has_config) {
        memcpy(s_configured_ssid, ssid, strlen(ssid) + 1);
        memcpy(s_configured_password, password, strlen(password) + 1);
    }
    xSemaphoreGive(s_lock);
    if (err == ESP_OK) {
        err = esp_wifi_start();
        if (err == ESP_OK) {
            esp_err_t ps_err = esp_wifi_set_ps(WIFI_PS_NONE);
            if (ps_err != ESP_OK) {
                ESP_LOGW(TAG, "Disable power save failed: %s", esp_err_to_name(ps_err));
            }
        }
    }
done:
    xSemaphoreTake(s_lock, portMAX_DELAY);
    s_switching = false;
    if (err != ESP_OK) {
        s_started = false;
        s_want_connection = false;
        ESP_LOGE(TAG, "Switch Wi-Fi failed: %s; reboot to recover", esp_err_to_name(err));
    }
    xSemaphoreGive(s_lock);
    return err;
}

static void wifi_start_task(void *arg) {
  (void)arg;
  esp_err_t err = wifi_c6_start(CONFIG_WIFI_C6_SSID, CONFIG_WIFI_C6_PASSWORD);
  if (err != ESP_OK) {
    ESP_LOGE("app", "Wi-Fi startup failed: %s", esp_err_to_name(err));
  }
  vTaskDelete(NULL);
}

void wifi_start(void) {
    if (xTaskCreate(wifi_start_task, "wifi_start", 6144, NULL, 5, NULL) !=
        pdPASS) {
      ESP_LOGE("app", "Unable to create Wi-Fi startup task");
    }
}
