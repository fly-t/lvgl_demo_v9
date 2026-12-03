#include "dc_transport.h"
#include "cmd_queue.h"

#include "esp_log.h"
static const char *TAG = "dc_transport";

static dc_transport_sender_t dc_sender_fp;

void dc_transport_set_sender(dc_transport_sender_t sender)
{
    dc_sender_fp = sender;
}

int dc_sender(const uint8_t *data, size_t length)
{
    if (data == NULL || length == 0U || dc_sender_fp == NULL) {
        ESP_LOGW(TAG, "发送未执行: data=%p, length=%u, sender=%s",
                 data, (unsigned)length, dc_sender_fp != NULL ? "已注册" : "未注册");
        return -1;
    }

    return dc_sender_fp(data, length);
}

void dc_receiver(const uint8_t *data, uint16_t length){
    if (data == NULL) {
        return;
    }
    for (uint16_t i = 0; i < length; ++i) {
        queue_push(data[i]);
    }
}
