#ifndef DACAI_MSG_TYPE_H
#define DACAI_MSG_TYPE_H

#include <stdint.h>

/*
 * 大彩串口屏 B1 组态控件指令 —— 功能码（msg_type）汇总
 *
 * 来源：用户提供的 hmi_driver.c（大彩官方 MCU 驱动库）中
 *       所有 BEGIN_CMD(); TX_8(0xB1); TX_8(0xXX); 的第二个字节。
 *
 * 帧结构： EE B1 [msg_type] [参数...] FF FC FF FF
 * 屏幕端的 switch(msg_type) 里 MSG_SET_xxx / MSG_GET_xxx 即对应下面的值。
 *
 * 注意 1：同一 msg_type 对不同控件类型含义不同（例如 0x10 对按钮=设状态、
 * 对文本=写字符串、对进度条=写数值），具体看 control_type 和参数长度。
 *
 * 注意 2：本表来自【主机侧】驱动库。你之前贴的【屏幕端】SDK 片段中
 * MSG_SET_HIDDEN 与 MSG_SET_VISIBLE 是两个独立 case，而此驱动库只有 0x03
 * 一个值（SetControlVisiable(visible=0/1)），0x04 是 SetControlEnable。
 * 屏幕端 SDK 可能把 0x04 命名为 MSG_SET_VISIBLE，请以你工程里的头文件为准。
 */

/* ---- 画面与控件基础操作 ---- */
#define MSG_SET_CURRENT_SCREEN   0x00  /* SetScreen        切换画面 */
#define MSG_GET_CURRENT_SCREEN   0x01  /* GetScreen        读取/通知当前画面 ID */
#define MSG_SET_FOCUS            0x02  /* SetControlFocus  设置控件输入焦点 */
#define MSG_SET_VISIBLE          0x03  /* SetControlVisiable(visible=0) 隐藏控件/ SetControlVisiable(visible=1) 显示控件（同 0x03，靠参数区分） */
#define MSG_SET_ENABLE           0x04  /* SetControlEnable 设置触摸使能 */

/* ---- 文本格式化（FIRMWARE_VER >= 908） ---- */
#define MSG_SET_TEXT_FORMAT      0x07  /* SetTextInt32 / SetTextFloat 格式化文本显示 */

/* ---- 控件数据读写（最常用） ---- */
#define MSG_SET_DATA             0x10  /* SetButtonValue/SetTextValue/SetProgressValue/
                                         SetMeterValue/SetSelectorValue 写控件数据 */
#define MSG_GET_DATA             0x11  /* GetControlValue  读取控件数据/状态上报 */

/* ---- 批量更新 ---- */
#define MSG_BATCH_BEGIN          0x12  /* BatchBegin       开始批量更新（后续 TX_16(id)+TX_16(len)+data） */

/* ---- 弹出菜单 ---- */
#define MSG_SET_POPUP_MENU       0x13  /* ShowPopupMenu    显示/隐藏弹出菜单 */

/* ---- 控件颜色 ---- */
#define MSG_SET_BACK_COLOR       0x18  /* SetControlBackColor 设置控件背景色 */
#define MSG_SET_FORE_COLOR       0x19  /* SetControlForeColor 设置控件前景色 */

/* ---- 动画控件 ---- */
#define MSG_ANIM_START           0x20  /* AnimationStart    开始播放 */
#define MSG_ANIM_STOP            0x21  /* AnimationStop     停止播放 */
#define MSG_ANIM_PAUSE           0x22  /* AnimationPause    暂停播放 */
#define MSG_ANIM_PLAY_FRAME      0x23  /* AnimationPlayFrame 播放指定帧 */
#define MSG_ANIM_PLAY_PREV       0x24  /* AnimationPlayPrev 上一帧 */
#define MSG_ANIM_PLAY_NEXT       0x25  /* AnimationPlayNext 下一帧 */

/* ---- 曲线控件 ---- */
#define MSG_GRAPH_CHANNEL_ADD    0x30  /* GraphChannelAdd      添加通道 */
#define MSG_GRAPH_CHANNEL_DEL    0x31  /* GraphChannelDel      删除通道 */
#define MSG_GRAPH_DATA_ADD       0x32  /* GraphChannelDataAdd  添加数据 */
#define MSG_GRAPH_DATA_CLEAR     0x33  /* GraphChannelDataClear 清除数据 */
#define MSG_GRAPH_SET_VIEWPORT   0x34  /* GraphSetViewport     设置视图窗口 */

/* ---- 倒计时/定时器控件 ---- */
#define MSG_TIMER_SET            0x40  /* SeTimer       设置倒计时 */
#define MSG_TIMER_START          0x41  /* StartTimer    开启倒计时 */
#define MSG_TIMER_STOP           0x42  /* StopTimer     停止倒计时 */
#define MSG_TIMER_PAUSE          0x44  /* PauseTimer    暂停倒计时 */

/* ---- 数据记录控件 ---- */
#define MSG_RECORD_SET_EVENT     0x50  /* Record_SetEvent    触发警告 */
#define MSG_RECORD_RESET_EVENT   0x51  /* Record_ResetEvent  解除警告 */
#define MSG_RECORD_ADD           0x52  /* Record_Add         添加常规记录 */
#define MSG_RECORD_CLEAR         0x53  /* Record_Clear       清除记录数据 */
#define MSG_RECORD_SET_OFFSET    0x54  /* Record_SetOffset   设置显示偏移 */
#define MSG_RECORD_GET_COUNT     0x55  /* Record_GetCount    获取当前记录数目 */

/* ---- 历史曲线控件（FIRMWARE_VER >= 921） ---- */
#define MSG_HGRAPH_SET_VALUE     0x60  /* HistoryGraph_SetValueInt8/16/32/Float 设置采样值 */
#define MSG_HGRAPH_ENABLE        0x61  /* HistoryGraph_EnableSampling 允许/禁止采样 */
#define MSG_HGRAPH_SHOW_CHANNEL  0x62  /* HistoryGraph_ShowChannel 显示/隐藏通道 */
#define MSG_HGRAPH_SET_TIME      0x63  /* HistoryGraph_SetTimeLength/FullScreen/Zoom 时间设置 */

/* ---- 滑块控件(SetSliderValue) ---- */
#define MSG_SET_SLIDER_VALUE     0x70  /* SetSliderValue     设置滑块值 */


/* ---- 控件数值保存到 FLASH（FIRMWARE_VER >= 921） ---- */
#define MSG_FLASH_SAVE_BEGIN     0xAA  /* FlashBeginSaveControl */
#define MSG_FLASH_RESTORE        0xAB  /* FlashRestoreControl */

/*
 * 哪些 msg_type 带 control_type（控件类型）字段？
 *
 * 【主机下发方向 EE B1 [msg_type] ...】：
 *   只有 MSG_SET_DATA(0x10) 和 MSG_GET_DATA(0x11) 这两条是"按控件类型解释数据的通用通道"，
 *   但下发帧里并【不】携带 control_type 字节 —— 数据写到哪个控件由 C_id 决定，
 *   数据怎么解释由该控件在上位机里预配的类型决定：
 *     按钮  -> 1 字节 Status
 *     文本  -> 字符串（ASCII/GBK）
 *     进度条/滑块/仪表 -> 4 字节数值
 *     选择控件 -> 1 字节 item
 *     图标  -> 2 字节帧 ID
 *   其余 msg_type（00/01/02/03/04/07/12/13/18/19/20~25/30~34/40~44/50~55/60~63/AA/AB）
 *   都是专用指令，帧格式固定，不需要也不携带 control_type。
 *
 * 【屏幕上传方向 EE B1 11 ...】：
 *   上传帧【固定带】control_type，位置在 S_id(2)+C_id(2) 之后：
 *     EE B1 11 S_id C_id Control_type [数据] FF FC FF FF
 *     Control_type: 0x10 按钮 / 0x11 文本 / 0x12 进度条 / 0x13 滑块 /
 *                   0x14 仪表 / 0x15 选择控件 / 0x16 图标 …
 *   所以解析屏幕上传帧时，先取 control_type 再决定后面数据的格式。
 */

/* ---- 非 B1 基本指令（同样出自该驱动库，供对照，不属于组态控件 msg_type） ---- */
#define CMD_CLEAN_SCREEN         0x01  /* GUI_CleanScreen */
#define CMD_HAND_SHAKE           0x04  /* SetHandShake */
#define CMD_CLEAR_LAYER          0x05  /* ClearLayer */
#define CMD_LOCK_DEVICE         0x08  /* LockDeviceConfig   （后跟 5 字节密钥） */
#define CMD_UNLOCK_DEVICE        0x09  /* UnlockDeviceConfig （后跟 5 字节密钥） */
#define CMD_SET_BACKLIGHT        0x60  /* SetBackLight */
#define CMD_SET_BUZZER           0x61  /* SetBuzzer */
#define CMD_TOUCH_OPTION         0x70  /* SetTouchPaneOption */
#define CMD_CALIBRATE            0x72  /* CalibrateTouchPane */
#define CMD_TOUCH_TEST           0x73  /* TestTouchPane */
#define CMD_SET_BAUD             0xA0  /* SetCommBps */
#define CMD_WRITE_LAYER          0xA1  /* WriteLayer */
#define CMD_DISPLAY_LAYER        0xA2  /* DisplyLayer */
#define CMD_COPY_LAYER           0xA4  /* CopyLayer */
#define CMD_SCREEN_UPDATE_EN     0xB3  /* SetScreenUpdateEnable */
#define CMD_SD_FILE              0x36  /* SD_IsInsert/CreateFile/WriteFile/... （第二字节为子功能） */
#define CMD_READ_RTC             0x82  /* ReadRTC */
#define CMD_SHOW_KEYBOARD        0x86  /* ShowKeyboard */
#define CMD_WRITE_USER_FLASH     0x87  /* WriteUserFlash */
#define CMD_READ_USER_FLASH      0x88  /* ReadUserFlash */
#define CMD_SET_LANGUAGE         0xC1  /* SetLanguage */

#endif
