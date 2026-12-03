#ifndef __UPDATE_UI_H__
#define __UPDATE_UI_H__
// Auther: Tengfei
// Date: 2024-11-29
// Description: update ui

#include <stdint.h>

void update_ui_init(void);

void UpdateUI(void);   // 更新UI数据
void NotifySetData(uint16_t screen_id, uint16_t widget_id, uint8_t* data, uint16_t length);

#endif   // __UPDATE_UI_H__
