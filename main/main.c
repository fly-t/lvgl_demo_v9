#include "lvgl.h"
#include "bsp/esp-bsp.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ui.h"
#include "wifi_c6.h"
#include "app_integration.h"
#include "dacai_main.h"
#include "dacai_task.h"
#include "esp_log.h"
#include <errno.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <unistd.h>


static const char *TAG = "app";

#define TCP_SERVER_IP "192.168.101.59"
#define TCP_SERVER_PORT 6666
#define TCP_SEND_INTERVAL_MS 1000

static int s_tcp_socket = -1;

static int dc_socket_send(const uint8_t *data, size_t length)
{
    if (s_tcp_socket < 0) {
        ESP_LOGE(TAG, "DaCai socket 发送时 TCP 未连接");
        return -1;
    }

    int sent = (int)send(s_tcp_socket, data, length, 0);
    if (sent < 0) {
        ESP_LOGE(TAG, "DaCai socket 发送失败: errno=%d", errno);
    } else {
        // ESP_LOGI(TAG, "DaCai socket 已发送 %d/%u 字节", sent, (unsigned)length);
    }
    return sent;
}

static void tcp_client_task(void *arg)
{
    (void)arg;
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(TCP_SERVER_PORT),
    };
    inet_pton(AF_INET, TCP_SERVER_IP, &server_addr.sin_addr);

    while (1) {
        esp_netif_ip_info_t ip_info;
        if (wifi_c6_get_ip_info(&ip_info) != ESP_OK) {
            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }

        int sock = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);
        if (sock < 0) {
            ESP_LOGE(TAG, "TCP socket failed: errno=%d", errno);
            vTaskDelay(pdMS_TO_TICKS(2000));
            continue;
        }

        ESP_LOGI(TAG, "Connecting to %s:%d", TCP_SERVER_IP, TCP_SERVER_PORT);
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) != 0) {
            ESP_LOGW(TAG, "TCP connect failed: errno=%d", errno);
            close(sock);
            vTaskDelay(pdMS_TO_TICKS(2000));
            continue;
        }

        ESP_LOGI(TAG, "TCP connected");
        s_tcp_socket = sock;
        app_integration_set_sender(dc_socket_send);
        // TickType_t last_send = xTaskGetTickCount();
        while (1) {
            fd_set read_fds;
            FD_ZERO(&read_fds);
            FD_SET(sock, &read_fds);
            struct timeval timeout = {.tv_sec = 0, .tv_usec = 100000};
            int ready = select(sock + 1, &read_fds, NULL, NULL, &timeout);
            if (ready < 0) {
                ESP_LOGW(TAG, "TCP select failed: errno=%d", errno);
                break;
            }
            if (ready > 0 && FD_ISSET(sock, &read_fds)) {
                uint8_t recv_buf[256];
                ssize_t received = recv(sock, recv_buf, sizeof(recv_buf), 0);
                if (received <= 0) {
                    if (received == 0) {
                        ESP_LOGW(TAG, "TCP server closed connection");
                    } else {
                        ESP_LOGW(TAG, "TCP receive failed: errno=%d", errno);
                    }
                    break;
                }
                app_integration_receiver(recv_buf, (uint16_t)received);
            }

            // if ((TickType_t)(xTaskGetTickCount() - last_send) >=
            //     pdMS_TO_TICKS(TCP_SEND_INTERVAL_MS)) {
            //     static const char message[] = "hello\n";
            //     ssize_t sent = send(sock, message, sizeof(message) - 1, 0);
            //     if (sent < 0) {
            //         ESP_LOGW(TAG, "TCP send failed: errno=%d", errno);
            //         break;
            //     }
            //     ESP_LOGI(TAG, "Sent hello");
            //     last_send = xTaskGetTickCount();
            // }
        }

        app_integration_set_sender(NULL);
        s_tcp_socket = -1;
        shutdown(sock, 0);
        close(sock);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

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

    if (xTaskCreate(tcp_client_task, "tcp_client", 4096, NULL, 5, NULL) != pdPASS) {
        ESP_LOGE(TAG, "Unable to create TCP client task");
    }

    if (dacai_task_init() == NULL) {
        ESP_LOGE(TAG, "Unable to create DaCai task");
    }

    bsp_display_lock(-1);
    ui_init();
    app_integration_init();
    bsp_display_unlock();

    xTaskCreate(eez_ui_task, "eez_ui", 4096, NULL, 5, NULL);
}
