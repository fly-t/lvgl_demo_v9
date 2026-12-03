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
#include "esp_log.h"
#include <stdio.h>

static const char* TAG = "tools";


static inline lv_obj_t *get_screen_by_id(uint16_t screen_id)
{
    switch (screen_id) {
        case 1:   return objects.main;    // 1
        case 2:   return objects.wifi;    // 2
        case 3: return objects.system;    // 3
        default:               return NULL;
    }
}



/* 根据 LVGL 对象映射对应的 DaCai 控件编号。 */
static inline int lvgl_obj_to_id(lv_obj_t *target,
                           uint16_t *screen_id,
                           uint16_t *widget_id)
{
    if (target == NULL || screen_id == NULL || widget_id == NULL) {
        return -1;
    }

    const char *name = lv_obj_get_name(target);
         
    unsigned int page = 0;
    unsigned int widget = 0;

    char extra;
    if (name == NULL ||
        sscanf(name, "lv_%u_%u%c", &page, &widget, &extra) != 2 ||
        page > UINT16_MAX ||
        widget > UINT16_MAX) {
        ESP_LOGW(TAG, "控件名称无法解析: %s", name != NULL ? name : "(空)");
        return -1;
    }
    
    *screen_id = (uint16_t)page;
    *widget_id = (uint16_t)widget;
    ESP_LOGI(TAG, "page:%u, widget:%u", page, widget);

    return 0;
}

static inline int id_to_lvgl_obj(uint16_t screen_id,
                                 uint16_t widget_id,
                                 lv_obj_t **out_obj)
{
    if (out_obj == NULL) return -1;
    *out_obj = NULL;

    char name[16];
    snprintf(name, sizeof(name), "lv_%02u_%02u", screen_id, widget_id);

    lv_obj_t *found = lv_obj_find_by_name(get_screen_by_id(screen_id), name);
    if (found == NULL) return -2;      /* 没找到 */

    *out_obj = found;
    return 0;                          /* 成功 */
}





#ifdef __cplusplus
}
#endif
#endif // __TOOLS_H__

