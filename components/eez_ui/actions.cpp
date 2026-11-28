#include "actions.h"
#include "screens.h"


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
