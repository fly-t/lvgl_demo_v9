#include "actions.h"
#include "screens.h"

#include "esp_app_desc.h"
#include "esp_log.h"

constexpr const char *TAG = "lvgl_actions";
static eez_button_action_handler_t s_button_action_handler;

void eez_ui_set_button_action_handler(eez_button_action_handler_t handler)
{
    s_button_action_handler = handler;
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
    
    const esp_app_desc_t *app_desc = esp_app_get_description();
    ESP_LOGI(TAG, "Firmware version: %s", app_desc->version);
    lv_label_set_text_fmt(objects.lab_version, "  Ver_%s", app_desc->version);
}

void action_btn_clicked(lv_event_t *e)
{
    if (s_button_action_handler != nullptr) {
        s_button_action_handler(e);
    }
}
