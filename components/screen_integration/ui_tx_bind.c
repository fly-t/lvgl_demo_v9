/**
 * @file ui_tx_bind.c
 * @brief 发送数据到STM32的绑定函数实现
 * @author Tengfei Zhang (izhangtengfei@163.com)
 * @version 1.0
 * @date 2026-12-04 
 * 
 * @copyright Copyright (c) 2026  Tengfei Zhang All rights reserved
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2026-12-04 <td>1.0     <td>tengfei     <td>action_bind
 * </table>
 */
#include "ui_tx_bind.h"
#include "tools.h"
#include "hmi_driver.h"


/* eez中extern 按钮的native回调 */
void action_btn_clicked(lv_event_t *e)
{
    uint16_t control_id = 0;
    uint16_t page_id = 0;
    lv_obj_t *target = (lv_obj_t *)lv_event_get_target(e);
    if (lvgl_obj_to_id(target, &page_id, &control_id) != 0) {
        return;
    }
    const int32_t value = lv_obj_has_state(target, LV_STATE_CHECKED);

    /* 点击事件映射为按下；需要发送弹起时可在释放事件中发送。 */
    SetButtonValue(page_id, control_id, value);
}


/* eez中extern slidebar的native回调 */
void action_slidebar_changed(lv_event_t *e)
{
    uint16_t control_id = 0;
    uint16_t page_id = 0;
    lv_obj_t *target = (lv_obj_t *)lv_event_get_target(e);
    
    const int32_t value = lv_slider_get_value(target);

    if (lvgl_obj_to_id(target, &page_id, &control_id) != 0) {
        return;
    }

    /* 点击事件映射为按下；需要发送弹起时可在释放事件中发送。 */
    SetSliderValue(page_id, control_id, (uint32_t)value);
}
