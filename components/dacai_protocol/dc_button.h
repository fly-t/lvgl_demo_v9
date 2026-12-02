#ifndef DC_BUTTON_H
#define DC_BUTTON_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** 按钮控件指令的主指令码。 */
#define DC_BUTTON_COMMAND                 0xB1U
/** 按钮状态上报/查询应答的子指令码。 */
#define DC_BUTTON_SUBCOMMAND_REPORT_STATE 0x11U
/** 按钮控件类型字段。 */
#define DC_BUTTON_CONTROL_TYPE            0x10U
/** 按钮子类型字段：开关型按钮（默认类型）。 */
#define DC_BUTTON_SUBTYPE_SWITCH          0x01U

/** 协议帧固定帧头。 */
#define DC_BUTTON_FRAME_HEADER            0xEEU
/** 帧尾第 1 字节。 */
#define DC_BUTTON_FRAME_END_0             0xFFU
/** 帧尾第 2 字节。 */
#define DC_BUTTON_FRAME_END_1             0xFCU
/** 帧尾第 3 字节。 */
#define DC_BUTTON_FRAME_END_2             0xFFU
/** 帧尾第 4 字节。 */
#define DC_BUTTON_FRAME_END_3             0xFFU
/** 按钮状态帧长度（含帧头、指令、字段和帧尾），单位：字节。 */
#define DC_BUTTON_FRAME_SIZE              14U
/** 按钮协议接收缓冲区可使用的最大帧长，单位：字节。 */
#define DC_BUTTON_MAX_FRAME_SIZE          1024U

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
