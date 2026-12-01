#ifndef DC_BUTTON_H
#define DC_BUTTON_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** 设置控件按下或弹起状态的指令码。 */
#define DC_BUTTON_COMMAND              0xB1U
#define DC_BUTTON_SUBCOMMAND_SET_STATE 0x10U

#define DC_BUTTON_FRAME_HEADER         0xEEU
#define DC_BUTTON_FRAME_END_0          0xFFU
#define DC_BUTTON_FRAME_END_1          0xFCU
#define DC_BUTTON_FRAME_END_2          0xFFU
#define DC_BUTTON_FRAME_END_3          0xFFU
#define DC_BUTTON_FRAME_SIZE            12U
#define DC_BUTTON_MAX_FRAME_SIZE        1024U

typedef enum {
    DC_BUTTON_RELEASED = 0x00,
    DC_BUTTON_PRESSED  = 0x01,
} dc_button_status_t;

/**
 * 编码按钮状态设置指令。
 *
 * 画面编号和控件编号均为 16 位，按高字节在前的顺序写入。
 * 成功时返回帧长度 DC_BUTTON_FRAME_SIZE，参数无效时返回 0。
 */
size_t dc_button_encode_set_state(uint8_t *buffer,
                                  size_t buffer_size,
                                  uint16_t screen_id,
                                  uint16_t control_id,
                                  dc_button_status_t status);

#ifdef __cplusplus
}
#endif

#endif /* DC_BUTTON_H */
