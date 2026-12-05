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
 * @param  screen_id        页面id
 * @param  widget_id        组件id
 * @param  data             数据
 * @param  length           长度
 */
void NotifySetData(uint16_t screen_id, uint16_t widget_id, uint8_t *data, uint16_t length) {


    lv_obj_t *obj;
    if (id_to_lvgl_obj(screen_id, widget_id, &obj) != 0) {
        ESP_LOGE(TAG, "label s_id=%u w_id=%u len=%u", screen_id, widget_id, length);
        return;
    }

    ESP_LOGI(TAG, "label s_id=%u w_id=%u len=%u--data:%s", screen_id, widget_id, length, (char*)data);

    bsp_display_lock(-1);
    lv_label_set_text(obj, (char*)data);
    bsp_display_unlock();
    

}


/**
 * @brief 修改slider
    * @param  screen_id        页面id
    * @param  widget_id        组件id
    * @param  value            值
 */
void NotifySetSliderValue(uint16_t screen_id, uint16_t widget_id, uint32_t value) {
    lv_obj_t *obj;
    if (id_to_lvgl_obj(screen_id, widget_id, &obj) != 0) {
        ESP_LOGE(TAG, "slider s_id=%u w_id=%u value=%u", screen_id, widget_id, value);
        return;
    }

    ESP_LOGI(TAG, "slider s_id=%u w_id=%u value=%u", screen_id, widget_id, value);

    bsp_display_lock(-1);
    lv_slider_set_value(obj,(int32_t)value,LV_ANIM_OFF);
    lv_obj_send_event(obj, LV_EVENT_VALUE_CHANGED, NULL);
    bsp_display_unlock();
}

/**
 * @brief 修改组件颜色
 * @param  screen_id        页面id
 * @param  widget_id        组件id
 * @param  rgb565            RGB565颜色值
 */
void NotifySetBgColor(uint16_t screen_id, uint16_t widget_id, uint16_t rgb565) {
    lv_obj_t *obj;
    if (id_to_lvgl_obj(screen_id, widget_id, &obj) != 0) {
        ESP_LOGE(TAG, "bg color s_id=%u w_id=%u value=%04x", screen_id, widget_id, rgb565);
        return;
    }

    ESP_LOGI(TAG, "bg color s_id=%u w_id=%u value=%04x", screen_id, widget_id, rgb565);

    bsp_display_lock(-1);
    // rgb565转换成RGB888
    uint8_t r = ((rgb565 >> 11) & 0x1F) * 255 / 31;  // 31(2^5) → 255
    uint8_t g = ((rgb565 >> 5)  & 0x3F) * 255 / 63;  // 63(2^6) → 255
    uint8_t b =  (rgb565        & 0x1F) * 255 / 31;  //  0 → 0
    lv_color_t c = lv_color_make(r, g, b);          
    lv_obj_set_style_bg_color(obj, c, LV_PART_MAIN | LV_STATE_DEFAULT);
    bsp_display_unlock();
}
