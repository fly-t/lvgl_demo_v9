#include "actions.h"
#include "screens.h"

#include <cstring>
#include <cstdio>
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
    char connected_ssid[33];
    char connected_ip[16];
};

struct WifiCredentials {
    char ssid[33];
    char password[64];
};

/**
 * @brief 设置wifi刷新按钮刷新状态
 * @param  refreshing       是否刷新中
 */
void set_refresh_state(bool refreshing)
{
    if (objects.btn_refresh_wifi) {
        if (refreshing) lv_obj_add_state(objects.btn_refresh_wifi, LV_STATE_DISABLED);
        else lv_obj_clear_state(objects.btn_refresh_wifi, LV_STATE_DISABLED);
    }
    if (objects.label_refresh_wifi) {
        lv_label_set_text(objects.label_refresh_wifi, refreshing ? "Refreshing..." : "Refresh wifi");
    }
}

/* 声明函数 */
void scan_task(void *);

void show_wifi_list(void *)
{
    if (objects.panel_input_wifi_psd) {
        lv_obj_add_flag(objects.panel_input_wifi_psd, LV_OBJ_FLAG_HIDDEN);
    }
    if (objects.panl_wifi_list) {
        lv_obj_set_height(objects.panl_wifi_list, 800);
    }
    if (objects.keyboard) {
        lv_obj_add_flag(objects.keyboard, LV_OBJ_FLAG_HIDDEN);
    }
}


/**
 * @brief wifi连接任务
 * @brief 连接成功后隐藏密码输入框和键盘
 * @param  arg              My Param doc
 */
void connect_task(void *arg)
{
    auto *credentials = static_cast<WifiCredentials *>(arg);
    ESP_LOGI(kTag, "connect_task: connecting to SSID=\"%s\"", credentials->ssid);
    esp_err_t err = wifi_c6_connect_to(credentials->ssid, credentials->password);
    ESP_LOGI(kTag, "connect_task: result=%s", esp_err_to_name(err));
    
    /* 连接wifi成功后隐藏密码界面和键盘 */
    if (err == ESP_OK) {
        esp_netif_ip_info_t ip_info;
        for (int i = 0; i < 60; ++i) {
            vTaskDelay(pdMS_TO_TICKS(500));
            if (wifi_c6_get_ip_info(&ip_info) == ESP_OK) {
                ESP_LOGI(kTag, "connect_task: connected, updating UI");
                if (lv_async_call(show_wifi_list, nullptr) != LV_RESULT_OK) {
                    ESP_LOGE(kTag, "connect_task: failed to queue UI update");
                }
                if (xTaskCreate(scan_task, "wifi_refresh", 6144, nullptr, 5, nullptr) != pdPASS) {
                    ESP_LOGE(kTag, "connect_task: failed to start list refresh");
                }
                break;
            }
        }
    }
    delete credentials;
    vTaskDelete(nullptr);
}

/**
 * @brief 点击wifi ssid 按钮后显示键盘, 密码输入框
 * @brief 设置选中的ssid名字并调整 wifi 列表高度 
 * @brief 清空密码输入框
 * @param  event            My Param doc
 */
void wifi_item_clicked(lv_event_t *event)
{
    lv_obj_t *button = static_cast<lv_obj_t *>(lv_event_get_target(event));
    const char *ssid = static_cast<const char *>(lv_obj_get_user_data(button));
    ESP_LOGI(kTag, "wifi_item_clicked: ssid=%s", ssid ? ssid : "<null>");
    if (!ssid || !objects.lab_wifi_ssid || !objects.keyboard ||
        !objects.panel_input_wifi_psd || !objects.panl_wifi_list) {
        ESP_LOGE(kTag, "wifi_item_clicked: required object or SSID is null");
        return;
    }

    lv_label_set_text(objects.lab_wifi_ssid, ssid);
    lv_textarea_set_text(objects.textarea_wifi_psd, "");
    lv_obj_clear_flag(objects.keyboard, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(objects.panel_input_wifi_psd, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_height(objects.panl_wifi_list, 400);
}

/**
 * @brief 将扫描到的wifi信息做成btn追加到 `panel_wifi_item_list` 中
 * @param  user_data        My Param doc
 */
void append_scan_results(void *user_data)
{
    auto *result = static_cast<ScanResults *>(user_data);
    if (!result || !objects.panel_wifi_item_list) {
        ESP_LOGE(kTag, "append_scan_results: invalid pointer result=%p list=%p",
                 result, objects.panel_wifi_item_list);
        delete result;
        /* 设置刷新状态(可以刷新) */
        set_refresh_state(false);
        return;
    }

    /* 删除掉之前的旧的wifi对象 */
    lv_obj_t *list = objects.panel_wifi_item_list;
    uint32_t child_count = lv_obj_get_child_count(list);
    while (child_count > 0) {
        lv_obj_delete(lv_obj_get_child(list, --child_count));
    }

    /* 遍历扫描到的wifi对象 */
    for (uint16_t i = 0; i < result->count; ++i) {
        const wifi_ap_record_t &ap = result->records[i];
        char ssid[sizeof(ap.ssid) + 1] = {};
        std::memcpy(ssid, ap.ssid, sizeof(ap.ssid));
        if (ssid[0] == '\0') {
            std::strcpy(ssid, "<hidden>");
        }

        /* 创建按钮 */
        lv_obj_t *button = lv_button_create(list);
        if (!button) {
            ESP_LOGE(kTag, "append_scan_results: button creation failed at row %u", i);
            continue;
        }
        lv_obj_set_size(button, lv_pct(100), 50);
        lv_obj_set_style_shadow_opa(button, 0, LV_PART_MAIN);
        lv_obj_set_style_bg_color(button, lv_color_white(), LV_PART_MAIN);
        lv_obj_set_style_layout(button, LV_LAYOUT_FLEX, LV_PART_MAIN);
        lv_obj_set_style_flex_flow(button, LV_FLEX_FLOW_ROW, LV_PART_MAIN);
        lv_obj_set_style_flex_track_place(button, LV_FLEX_ALIGN_CENTER, LV_PART_MAIN);
        
        /* 这段代码为每个 Wi‑Fi 按钮单独分配一份 SSID 字符串 */
        char *button_ssid = new (std::nothrow) char[std::strlen(ssid) + 1];
        if (!button_ssid) {
            lv_obj_delete(button);
            continue;
        }
        std::strcpy(button_ssid, ssid);
        lv_obj_set_user_data(button, button_ssid);
        /* 增加按钮点击回调函数 */
        lv_obj_add_event_cb(button, wifi_item_clicked, LV_EVENT_CLICKED, nullptr);
        lv_obj_add_event_cb(button, [](lv_event_t *event) {
            auto *button = static_cast<lv_obj_t *>(lv_event_get_target(event));
            delete[] static_cast<char *>(lv_obj_get_user_data(button));
        }, LV_EVENT_DELETE, nullptr);

        /* 创建ssid标签 */
        lv_obj_t *label = lv_label_create(button);
        if (!label) {
            ESP_LOGE(kTag, "append_scan_results: label creation failed at row %u", i);
            continue;
        }
        lv_obj_set_style_text_color(label, lv_color_black(), LV_PART_MAIN);
        lv_label_set_text_fmt(label, "  %s", ssid);

        /* 已经连接的wifi后追加对钩符号 */
        if (result->connected_ssid[0] &&
            std::strcmp(ssid, result->connected_ssid) == 0) {
            lv_obj_t *ok = lv_label_create(button);
            if (ok) {
                lv_label_set_text(ok, LV_SYMBOL_OK);
                lv_obj_set_style_text_color(ok, lv_color_black(), LV_PART_MAIN);
            }
            /* 追加ip地址文字 */
            if (result->connected_ip[0]) {
                lv_obj_t *ip = lv_label_create(button);
                if (ip) {
                    lv_label_set_text_fmt(ip, "  [ %s ]", result->connected_ip);
                    lv_obj_set_style_text_color(ip, lv_color_hex(0x808080), LV_PART_MAIN);
                }
            }
        }

        /* 追加分隔线 */
        if (i + 1 < result->count) {
            lv_obj_t *line = lv_obj_create(list);
            lv_obj_set_size(line, lv_pct(100), 1);
            lv_obj_set_style_bg_color(line, lv_color_hex(0xD0D0D0), LV_PART_MAIN);
            lv_obj_set_style_bg_opa(line, LV_OPA_COVER, LV_PART_MAIN);
            lv_obj_set_style_border_width(line, 0, LV_PART_MAIN);
            lv_obj_set_style_pad_all(line, 0, LV_PART_MAIN);
        }
    }
    delete result;
    set_refresh_state(false);
}

/**
 * @brief wifi 扫描任务
 */
void scan_task(void *)
{
    ESP_LOGI(kTag, "scan_task: enter");
    auto *result = new (std::nothrow) ScanResults{};
    if (!result) {
        ESP_LOGE(kTag, "Unable to allocate scan results");

        /* 设置刷新状态(可以刷新) */
        if (lv_async_call([](void *) { set_refresh_state(false); }, nullptr) != LV_RESULT_OK) {
            ESP_LOGE(kTag, "scan_task: failed to restore refresh button");
        }
        vTaskDelete(nullptr);
        return;
    }
    uint16_t total = 0;
    esp_err_t connected_err = wifi_c6_get_connected_ssid(
        result->connected_ssid, sizeof(result->connected_ssid));
    if (connected_err == ESP_OK) {
        ESP_LOGI(kTag, "scan_task: already connected to %s", result->connected_ssid);
        esp_netif_ip_info_t ip_info;
        if (wifi_c6_get_ip_info(&ip_info) == ESP_OK) {
            snprintf(result->connected_ip, sizeof(result->connected_ip), IPSTR,
                     IP2STR(&ip_info.ip));
            ESP_LOGI(kTag, "scan_task: connected IP=%s", result->connected_ip);
        }
    } else {
        ESP_LOGW(kTag, "scan_task: connected SSID unavailable: %s",
                 esp_err_to_name(connected_err));
    }

    /* 调用 wifi 扫描 */
    result->error = wifi_c6_scan(result->records, kMaxWifiResults,
                                 &result->count, &total);
    
    if (result->error != ESP_OK) {
        ESP_LOGE(kTag, "Wi-Fi scan failed: %s", esp_err_to_name(result->error));
        result->count = 0;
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

    /* 调用lvgl wifi 组件绘制函数 */
    if (lv_async_call(append_scan_results, result) != LV_RESULT_OK) {
        ESP_LOGE(kTag, "scan_task: lv_async_call failed");
        delete result;
        /* 设置刷新状态(可以刷新) */
        if (lv_async_call([](void *) { set_refresh_state(false); }, nullptr) != LV_RESULT_OK) {
            ESP_LOGE(kTag, "scan_task: failed to restore refresh button");
        }
    }

    vTaskDelete(nullptr);
}

} // namespace

/**
 * @brief wifi刷新按钮按下后创建wifi扫描任务
 * @param  e                My Param doc
 */
void action_btn_refresh_wifi_clicked(lv_event_t *e)
{
    (void)e;
    /* 设置刷新状态(刷新中) */
    set_refresh_state(true);
    if (xTaskCreate(scan_task, "wifi_scan", 6144, nullptr, 5, nullptr) != pdPASS) {
        ESP_LOGE(kTag, "Unable to create Wi-Fi scan task");
        /* 设置刷新状态(可以刷新) */
        set_refresh_state(false);
    } else {
        ESP_LOGI(kTag, "action_btn_refresh_wifi_clicked: scan task created");
    }
}


/**
 * @brief 连接按钮点击后创建连接任务连接对应wifi
 * @param  e                My Param doc
 */
void action_btn_wifi_psd_sure(lv_event_t *e)
{
    (void)e;
    if (!objects.lab_wifi_ssid || !objects.textarea_wifi_psd) {
        ESP_LOGE(kTag, "Wi-Fi connect: SSID label or password field is null");
        return;
    }

    const char *ssid = lv_label_get_text(objects.lab_wifi_ssid);
    const char *password = lv_textarea_get_text(objects.textarea_wifi_psd);
    if (!ssid || !ssid[0] || !password) {
        ESP_LOGE(kTag, "Wi-Fi connect: empty SSID or invalid password field");
        return;
    }
    size_t ssid_len = std::strlen(ssid);
    size_t password_len = std::strlen(password);
    if (ssid_len > 32 || password_len > 63 ||
        (password_len != 0 && password_len < 8)) {
        ESP_LOGE(kTag, "Wi-Fi connect: invalid credential length (SSID=%u, password=%u)",
                 static_cast<unsigned>(ssid_len), static_cast<unsigned>(password_len));
        return;
    }

    auto *credentials = new (std::nothrow) WifiCredentials{};
    if (!credentials) {
        ESP_LOGE(kTag, "Wi-Fi connect: unable to allocate credentials");
        return;
    }
    std::memcpy(credentials->ssid, ssid, ssid_len + 1);
    std::memcpy(credentials->password, password, password_len + 1);
    if (xTaskCreate(connect_task, "wifi_connect", 6144, credentials, 5, nullptr) != pdPASS) {
        ESP_LOGE(kTag, "Wi-Fi connect: unable to create task");
        delete credentials;
    }
}



/**
 * @brief 点击5次按钮显示开发者模式
 * @param  e                My Param doc
 */
void action_btn_version_clicked(lv_event_t *e)
{
    (void)e;
    static uint8_t click_count = 0;
    if (click_count < 5) {
        ++click_count;
    }
    if (click_count == 5) {
        if (objects.btn_dev) {
            lv_obj_clear_flag(objects.btn_dev, LV_OBJ_FLAG_HIDDEN);
        }
        if (objects.line_dev) {
            lv_obj_clear_flag(objects.line_dev, LV_OBJ_FLAG_HIDDEN);
        }
    }
}
