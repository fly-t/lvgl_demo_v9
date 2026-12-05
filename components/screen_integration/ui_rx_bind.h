/**
 * @file ui_rx_bind.h
 * @brief 接收STM32的数据修改ui
 * @author Tengfei Zhang (izhangtengfei@163.com)
 * @version 1.0
 * @date 2026-12-04 08:26
 * 
 * @copyright Copyright (c) 2026  Tengfei Zhang All rights reserved
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2026-12-04 08:26 <td>1.0     <td>peanutBean     <td>内容
 * </table>
 */

#ifndef __UI_RX_BIND_H__
#define __UI_RX_BIND_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 覆盖 dacai_protocol 中的弱符号 NotifySetData，
 *        根据 screen_id 和 widget_id 更新 EEZ LVGL 对象。
 */
void NotifySetData(uint16_t screen_id, uint16_t widget_id, uint8_t *data, uint16_t length);
void NotifySetSliderValue(uint16_t screen_id, uint16_t widget_id, uint32_t value) ;
void NotifySetBgColor(uint16_t screen_id, uint16_t widget_id, uint16_t rgb565);
#ifdef __cplusplus
}
#endif

#endif // __UI_RX_BIND_H__
