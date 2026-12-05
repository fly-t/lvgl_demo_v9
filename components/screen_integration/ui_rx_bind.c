#include "ui_rx_bind.h"
#include "bsp/esp-bsp.h"
#include "misc/lv_types.h"
#include "tools.h"
#include "vars.h"

#include "widgets/label/lv_label.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "esp_log.h"
static const char* TAG = "ui_rx_bind";

#define UI_RX_QUEUE_LEN     32
#define UI_RX_TEXT_MAX_LEN  64

typedef enum {
    UI_RX_MSG_LABEL = 0,
    UI_RX_MSG_SLIDER,
    UI_RX_MSG_BG_COLOR,
    UI_RX_MSG_BTN_STATE,
} ui_rx_msg_type_t;

typedef struct {
    ui_rx_msg_type_t type;
    uint16_t screen_id;
    uint16_t widget_id;
    union {
        char text[UI_RX_TEXT_MAX_LEN];
        uint32_t slider_val;
        uint16_t rgb565;
        int32_t btn_state;
    } data;
} ui_rx_msg_t;

static QueueHandle_t s_ui_rx_queue = NULL;
static lv_timer_t *s_ui_rx_timer = NULL;

static void ui_rx_timer_cb(lv_timer_t *timer)
{
    (void)timer;
    ui_rx_msg_t msg;

    while (xQueueReceive(s_ui_rx_queue, &msg, 0) == pdTRUE) {
        lv_obj_t *obj = NULL;
        if (id_to_lvgl_obj(msg.screen_id, msg.widget_id, &obj) != 0 || obj == NULL) {
            ESP_LOGE(TAG, "obj not found s_id=%u w_id=%u", msg.screen_id, msg.widget_id);
            continue;
        }

        switch (msg.type) {
        case UI_RX_MSG_LABEL:
            if (lv_obj_check_type(obj, &lv_label_class)) {
                lv_label_set_text(obj, msg.data.text);
            } else {
                ESP_LOGW(TAG, "s_id=%u w_id=%u is not a label", msg.screen_id, msg.widget_id);
            }
            break;

        case UI_RX_MSG_SLIDER:
            lv_slider_set_value(obj, (int32_t)msg.data.slider_val, LV_ANIM_OFF);
            lv_obj_send_event(obj, LV_EVENT_VALUE_CHANGED, NULL);
            break;

        case UI_RX_MSG_BG_COLOR: {
            uint16_t rgb565 = msg.data.rgb565;
            uint8_t r = ((rgb565 >> 11) & 0x1F) * 255 / 31;
            uint8_t g = ((rgb565 >> 5)  & 0x3F) * 255 / 63;
            uint8_t b =  (rgb565        & 0x1F) * 255 / 31;
            lv_obj_set_style_bg_color(obj, lv_color_make(r, g, b), LV_PART_MAIN | LV_STATE_DEFAULT);
            break;
        }

        case UI_RX_MSG_BTN_STATE:
            if (msg.data.btn_state) {
                lv_obj_add_state(obj, LV_STATE_CHECKED);
            } else {
                lv_obj_clear_state(obj, LV_STATE_CHECKED);
            }
            break;
        }
    }
}

static void ui_rx_ensure_init(void)
{
    if (s_ui_rx_queue == NULL) {
        s_ui_rx_queue = xQueueCreate(UI_RX_QUEUE_LEN, sizeof(ui_rx_msg_t));
    }
    if (s_ui_rx_timer == NULL && s_ui_rx_queue != NULL) {
        bsp_display_lock(-1);
        if (s_ui_rx_timer == NULL) {
            s_ui_rx_timer = lv_timer_create(ui_rx_timer_cb, 10, NULL);
        }
        bsp_display_unlock();
    }
}


/**
 * @brief 修改标签
 * @param  screen_id        页面id
 * @param  widget_id        组件id
 * @param  data             数据
 * @param  length           长度
 */
void NotifySetData(uint16_t screen_id, uint16_t widget_id, uint8_t *data, uint16_t length) {
    ui_rx_ensure_init();
    if (s_ui_rx_queue == NULL) return;

    /* 拦截启动按钮同步状态 */
    if (screen_id == 1 && widget_id == 1) {
        int32_t state = 0;
        if (data != NULL && length > 0) {
            if (strncmp((const char *)data, "Start", length) == 0 ||
                strncmp((const char *)data, "1", length) == 0) {
                state = 1;
            }
        }
        set_var_btn_start_statue(state);

        ui_rx_msg_t msg = {
            .type = UI_RX_MSG_BTN_STATE,
            .screen_id = screen_id,
            .widget_id = widget_id,
            .data.btn_state = state,
        };
        if (xQueueSend(s_ui_rx_queue, &msg, 0) != pdTRUE) {
            ESP_LOGW(TAG, "ui_rx_queue full, btn_state s_id=%u w_id=%u", screen_id, widget_id);
        }
        ESP_LOGW(TAG, "sync btn start!!, btn_state s_id=%u w_id=%u state:%d", screen_id, widget_id, state);

        return;
    }

    ui_rx_msg_t msg = {
        .type = UI_RX_MSG_LABEL,
        .screen_id = screen_id,
        .widget_id = widget_id,
    };
    ESP_LOGI(TAG, "label s_id=%u w_id=%u len=%u--data:%s", screen_id, widget_id, length, (char*)data);

    uint16_t copy_len = (length < UI_RX_TEXT_MAX_LEN - 1) ? length : (UI_RX_TEXT_MAX_LEN - 1);
    if (data != NULL && copy_len > 0) {
        memcpy(msg.data.text, data, copy_len);
    }
    msg.data.text[copy_len] = '\0';

    if (xQueueSend(s_ui_rx_queue, &msg, 0) != pdTRUE) {
        ESP_LOGW(TAG, "ui_rx_queue full, drop label s_id=%u w_id=%u", screen_id, widget_id);
    }
}


/**
 * @brief 修改slider
 * @param  screen_id        页面id
 * @param  widget_id        组件id
 * @param  value            值
 */
void NotifySetSliderValue(uint16_t screen_id, uint16_t widget_id, uint32_t value) {
    ui_rx_ensure_init();
    if (s_ui_rx_queue == NULL) return;

    ui_rx_msg_t msg = {
        .type = UI_RX_MSG_SLIDER,
        .screen_id = screen_id,
        .widget_id = widget_id,
        .data.slider_val = value,
    };
    if (xQueueSend(s_ui_rx_queue, &msg, 0) != pdTRUE) {
        ESP_LOGW(TAG, "ui_rx_queue full, drop slider s_id=%u w_id=%u", screen_id, widget_id);
    }
}

/**
 * @brief 修改组件颜色
 * @param  screen_id        页面id
 * @param  widget_id        组件id
 * @param  rgb565            RGB565颜色值
 */
void NotifySetBgColor(uint16_t screen_id, uint16_t widget_id, uint16_t rgb565) {
    ui_rx_ensure_init();
    if (s_ui_rx_queue == NULL) return;

    ui_rx_msg_t msg = {
        .type = UI_RX_MSG_BG_COLOR,
        .screen_id = screen_id,
        .widget_id = widget_id,
        .data.rgb565 = rgb565,
    };
    if (xQueueSend(s_ui_rx_queue, &msg, 0) != pdTRUE) {
        ESP_LOGW(TAG, "ui_rx_queue full, drop bg_color s_id=%u w_id=%u", screen_id, widget_id);
    }
}
