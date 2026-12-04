#include "ui_rx_bind.h"
#include "bsp/esp-bsp.h"
#include "misc/lv_types.h"
#include "tools.h"

#include "widgets/label/lv_label.h"
#include <stddef.h>
#include <stdint.h>

#include "esp_log.h"
static const char* TAG = "ui_rx_bind";


/**
 * @brief 修改标签
 * @param  screen_id        My Param doc
 * @param  widget_id        My Param doc
 * @param  data             My Param doc
 * @param  length           My Param doc
 */
void NotifySetData(uint16_t screen_id, uint16_t widget_id, uint8_t *data, uint16_t length) {


    lv_obj_t *obj;
    if (id_to_lvgl_obj(screen_id, widget_id, &obj) != 0) {
        ESP_LOGE(TAG, "unhandled screen_id=%u widget_id=%u len=%u", screen_id, widget_id, length);
        return;
    }

    ESP_LOGI(TAG, "handled screen_id=%u widget_id=%u len=%u--data:%s", screen_id, widget_id, length, (char*)data);

    bsp_display_lock(-1);
    lv_label_set_text(obj, (char*)data);
    bsp_display_unlock();
    

}


/**
 * @brief 修改slider
 * @param  screen_id        My Param doc
 * @param  widget_id        My Param doc
 * @param  value            My Param doc
 */
void NotifySetSliderValue(uint16_t screen_id, uint16_t widget_id, uint32_t value) {
    lv_obj_t *obj;
    if (id_to_lvgl_obj(screen_id, widget_id, &obj) != 0) {
        ESP_LOGE(TAG, "unhandled slider screen_id=%u widget_id=%u value=%u", screen_id, widget_id, value);
        return;
    }

    ESP_LOGI(TAG, "handled slider screen_id=%u widget_id=%u value=%u", screen_id, widget_id, value);

    bsp_display_lock(-1);
    lv_slider_set_value(obj,(int32_t)value,LV_ANIM_OFF);
    lv_obj_send_event(obj, LV_EVENT_VALUE_CHANGED, NULL);
    bsp_display_unlock();
}
