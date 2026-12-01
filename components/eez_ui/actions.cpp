#include "actions.h"
#include "screens.h"
#include "dc_manager.h"

#include "esp_app_desc.h"
#include "esp_log.h"

constexpr const char *TAG = "lvgl_actions";
    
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

/* 根据 LVGL 对象查找对应的 DaCai 控件编号。 */
static bool dc_button_mapping(lv_obj_t *target, uint16_t *control_id)
{
    if (target == objects.lv_1) {
        *control_id = 1;
    } else if (target == objects.lv_2) {
        *control_id = 2;
    } else if (target == objects.lv_3) {
        *control_id = 3;
    } else if (target == objects.lv_4) {
        *control_id = 4;
    } else {
        return false;
    }

    return true;
}

void action_btn_clicked(lv_event_t *e)
{
    uint16_t control_id;
    lv_obj_t *target = static_cast<lv_obj_t *>(lv_event_get_target(e));
    if (!dc_button_mapping(target, &control_id)) {
        return;
    }

    /* 点击事件映射为按下；需要发送弹起时可在释放事件中发送。 */
    (void)dc_manager_set_button_state(1, control_id, DC_BUTTON_PRESSED);
}
