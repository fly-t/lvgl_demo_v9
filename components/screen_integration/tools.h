/**
 * @file app.h
 * @brief 
 * @author Tengfei Zhang (izhangtengfei@163.com)
 * @version 1.0
 * @date 2026-12-03 
 * 
 * @copyright Copyright (c) 2026  Tengfei Zhang All rights reserved
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2026-12-03 <td>1.0     <td>tengfei     <td>tools
 * </table>
 */
#ifndef __TOOLS_H__
#define __TOOLS_H__
#ifdef __cplusplus
extern "C"{
#endif

#include "lvgl.h"
#include <stdio.h>


/* 根据 LVGL 对象映射对应的 DaCai 控件编号。 */
int lvgl_obj_to_id( lv_obj_t *target,
                    uint16_t *screen_id,
                    uint16_t *widget_id);

/* 根据 DaCai 控件编号映射对应的 LVGL 对象。 */
int id_to_lvgl_obj( uint16_t screen_id,
                    uint16_t widget_id,
                    lv_obj_t **out_obj);

/* 注册屏幕对象 */
void register_screen(uint16_t screen_id, lv_obj_t *screen_obj);

#ifdef __cplusplus
}
#endif
#endif // __TOOLS_H__

