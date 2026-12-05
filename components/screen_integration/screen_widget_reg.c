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
    /* 按钮 */
    if (objects.lv_01_01) lv_obj_set_name(objects.lv_01_01, "lv_01_01");
    if (objects.lv_01_02) lv_obj_set_name(objects.lv_01_02, "lv_01_02");
    if (objects.lv_01_03) lv_obj_set_name(objects.lv_01_03, "lv_01_03");
    /* 标签 */
    if (objects.lv_01_60) lv_obj_set_name(objects.lv_01_60, "lv_01_60");
    if (objects.lv_01_61) lv_obj_set_name(objects.lv_01_61, "lv_01_61");
    if (objects.lv_01_62) lv_obj_set_name(objects.lv_01_62, "lv_01_62");
    if (objects.lv_01_63) lv_obj_set_name(objects.lv_01_63, "lv_01_63");
    if (objects.lv_01_64) lv_obj_set_name(objects.lv_01_64, "lv_01_64");
    if (objects.lv_01_65) lv_obj_set_name(objects.lv_01_65, "lv_01_65");
    if (objects.lv_01_66) lv_obj_set_name(objects.lv_01_66, "lv_01_66");
    if (objects.lv_01_67) lv_obj_set_name(objects.lv_01_67, "lv_01_67");
    if (objects.lv_01_68) lv_obj_set_name(objects.lv_01_68, "lv_01_68");
    /* slider */
    if (objects.lv_01_90) lv_obj_set_name(objects.lv_01_90, "lv_01_90");
    if (objects.lv_01_91) lv_obj_set_name(objects.lv_01_91, "lv_01_91");
}

