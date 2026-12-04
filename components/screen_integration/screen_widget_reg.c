/**
 * @file screen_widget_reg.c
 * @brief 屏幕和组件注册
 * @author Tengfei Zhang (izhangtengfei@163.com)
 * @version 1.0
 * @date 2026-12-01 
 * 
 * @copyright Copyright (c) 2026  Tengfei Zhang All rights reserved
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2026-12-01 <td>1.0     <td>tengfei     <td>screen_1
 * </table>
 */
#include "screen_widget_reg.h"
#include "tools.h"
#include "screens.h"


/**
 * @brief 注册需要mcu处理的组件名
 */
void screen_widget_main_register(void){
    register_screen(1, objects.main);
    if (objects.lv_01_01) lv_obj_set_name(objects.lv_01_01, "lv_01_01");
    if (objects.lv_01_02) lv_obj_set_name(objects.lv_01_02, "lv_01_02");
    if (objects.lv_01_03) lv_obj_set_name(objects.lv_01_03, "lv_01_03");
    if (objects.lv_01_04) lv_obj_set_name(objects.lv_01_04, "lv_01_04");
    if (objects.lv_01_66) lv_obj_set_name(objects.lv_01_66, "lv_01_66");
}

