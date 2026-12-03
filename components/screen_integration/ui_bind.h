#ifndef __UI_BIND_H__
#define __UI_BIND_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 覆盖 dacai_protocol 中的弱符号 NotifySetData，
 *        根据 screen_id 和 widget_id 更新 EEZ LVGL 对象。
 */
void NotifySetData(uint16_t screen_id, uint16_t widget_id, uint8_t *data, uint16_t length);

#ifdef __cplusplus
}
#endif

#endif // __UI_BIND_H__
