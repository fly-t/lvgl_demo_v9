#ifndef DC_MANAGER_H
#define DC_MANAGER_H

#include "dc_button.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 编码并发送按钮状态指令。 */
int dc_manager_set_button_state(uint16_t screen_id,
                                uint16_t control_id,
                                dc_button_status_t status);

#ifdef __cplusplus
}
#endif

#endif
