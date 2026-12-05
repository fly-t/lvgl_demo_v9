#include "hmi_driver.h"
#include "cmd_queue.h"
#include "cmd_process.h"
#include "dacai_main.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdbool.h>

#include "dacai_msg_type.h"

#define TIME_100MS 10            // 100毫秒(10个单位)
static bool IS_UPDATE = false;   // 更新标记

// volatile uint32 timer_tick_count = 0;   // 定时器节拍

uint8         cmd_buffer[CMD_MAX_SIZE];   // 指令缓存
static uint16 current_screen_id = 0;      // 当前画面ID
static int32  test_value        = 0;      // 测试值


#include <stdint.h>

__attribute__((weak)) void NotifySetData(uint16_t screen_id, uint16_t widget_id, uint8_t* data, uint16_t length){};
__attribute__((weak)) void NotifySetSliderValue(uint16_t screen_id, uint16_t widget_id, uint32_t value){};
__attribute__((weak)) void NotifySetBgColor(uint16_t screen_id, uint16_t widget_id, uint16_t rgb565){};

void dacai_socket_receive(const uint8_t *data, uint16_t length)
{
    if (data == NULL) {
        return;
    }
    for (uint16_t i = 0; i < length; ++i) {
        queue_push(data[i]);
    }
}   // 更新UI数据


/*!
 *  \brief  程序入口
 */
void dacai_task_entry(void* argument)
{
    qsize size = 0;
    // 清空串口接收缓冲区
    queue_reset();

    // 延时等待串口屏初始化完毕,必须等待300ms
    vTaskDelay(pdMS_TO_TICKS(300));

    while (1) {

        size = queue_find_cmd(cmd_buffer, CMD_MAX_SIZE);   // 从缓冲区中获取一条指令

        if (size > 0 && cmd_buffer[1] != 0x07)   // 接收到指令 ，及判断是否为开机提示
        {
            ProcessMessage((PCTRL_MSG)cmd_buffer, size);   // 指令处理
        }
        else if (size > 0 && cmd_buffer[1] == 0x07)   // 如果为指令0x07就软重置STM32
        {
            // __disable_fault_irq();
            // NVIC_SystemReset();
        }

        //    特别注意
        //
        // MCU不要频繁向串口屏发送数据，否则串口屏的内部缓存区会满，从而导致数据丢失(缓冲区大小：标准型8K，基本型4.7K)
        //    1)
        // 一般情况下，控制MCU向串口屏发送数据的周期大于100ms，就可以避免数据丢失的问题；
        //    2)
        // 如果仍然有数据丢失的问题，请判断串口屏的BUSY引脚，为高时不能发送数据给串口屏。

        // 这里为了演示方便，每200毫秒自动更新一次
        // 进一次中断10ms，timer_tick_count值+1,100*timer_tick_count = 1s
        // if (timer_tick_count % 2 == 0) {
        //     UpdateUI();
        // }
        // timer_tick_count++;
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}
/*!
 *  \brief  消息处理流程
 *  \param msg 待处理消息
 *  \param size 消息长度
 */
void ProcessMessage(PCTRL_MSG msg, uint16 size)
{
    uint8  cmd_type     = msg->cmd_type;               // 指令类型
    uint8  msg_type     = msg->msg_type;               // 消息的类型
    uint16 screen_id    = PTR2U16(&msg->screen_id);    // 画面ID
    uint16 control_id   = PTR2U16(&msg->control_id);   // 控件ID
    uint32 value        = PTR2U32(msg->param);         // 数值


    switch (cmd_type) {
        case NOTIFY_TOUCH_PRESS:     // 触摸屏按下
        case NOTIFY_TOUCH_RELEASE:   // 触摸屏松开
            NotifyTouchXY(cmd_buffer[1], PTR2U16(cmd_buffer + 2), PTR2U16(cmd_buffer + 4));
            break;
        case NOTIFY_WRITE_FLASH_OK:   // 写FLASH成功
            NotifyWriteFlash(1);
            break;
        case NOTIFY_WRITE_FLASH_FAILD:   // 写FLASH失败
            NotifyWriteFlash(0);
            break;
        case NOTIFY_READ_FLASH_OK:                          // 读取FLASH成功
            NotifyReadFlash(1, cmd_buffer + 2, size - 6);   // 去除帧头帧尾
            break;
        case NOTIFY_READ_FLASH_FAILD:   // 读取FLASH失败
            NotifyReadFlash(0, 0, 0);
            break;
        case NOTIFY_READ_RTC:   // 读取RTC时间
            NotifyReadRTC(cmd_buffer[2],
                          cmd_buffer[3],
                          cmd_buffer[4],
                          cmd_buffer[5],
                          cmd_buffer[6],
                          cmd_buffer[7],
                          cmd_buffer[8]);
            break;
        case NOTIFY_CONTROL:
        {
            switch (msg_type) {
                case MSG_SET_CURRENT_SCREEN:   // 切换画面
                    NotifyScreen(screen_id);   // 画面切换调动的函数
                    break;
                case MSG_GET_CURRENT_SCREEN:   // 画面ID变化通知
                    NotifyScreen(screen_id);   // 画面切换调动的函数
                    break;
                case MSG_SET_FOCUS:   // 控件输入焦点
                    //  TODO
                    // NotifyFocus(screen_id, control_id);
                    break;
                case MSG_SET_VISIBLE:   // 控件可见
                    //  TODO
                    // NotifyVisible(screen_id, control_id);
                    break;
                case MSG_SET_ENABLE:   // 控件使能
                    //  TODO
                    // NotifyEnable(screen_id, control_id);
                    break;
                case MSG_SET_TEXT_FORMAT:   // 文本格式化
                    //  TODO
                    // NotifyTextFormat(screen_id, control_id, msg->param);
                    break;
                case MSG_SET_DATA:   // 控件数据写入
                {
                    msg->param[size-11] = '\0';  // 确保字符串以空字符结尾
                    NotifySetData(screen_id, control_id, msg->param, size-7-4 );
                }
                    break;

                case MSG_SET_SLIDER_VALUE:   // slider控件数据写入
                {
                    uint32_t value = PTR2U32(msg->param);
                    NotifySetSliderValue(screen_id, control_id, value);
                }
                    break;
                case MSG_GET_DATA:   // 控件数据读取
                    //  TODO
                    //  NotifyGetData(screen_id, control_id);
                    break;
                
                case MSG_SET_BACK_COLOR:// 控件背景颜色设置
                {
                    uint16_t rgb565 = PTR2U16(msg->param);
                    NotifySetBgColor(screen_id, control_id, rgb565);
                }
                break;
            }
            break;
        }
        default: break;
    }
}

/*!
 *  \brief  画面切换通知
 *  \details  当前画面改变时(或调用GetScreen)，执行此函数
 *  \param screen_id 当前画面ID
 */
void NotifyScreen(uint16 screen_id) {}

/*!
 *  \brief  触摸坐标事件响应
 *  \param press 1按下触摸屏，3松开触摸屏
 *  \param x x坐标
 *  \param y y坐标
 */
void NotifyTouchXY(uint8 press, uint16 x, uint16 y)
{
    // TODO: 添加用户代码
}


/*!
 *  \brief  更新数据
 */
__attribute__((weak)) void UpdateUI(void) {}



/*!
 *  \brief  文本控件通知
 *  \details  当文本通过键盘更新(或调用GetControlValue)时，执行此函数
 *  \details  文本控件的内容以字符串形式下发到MCU，如果文本控件内容是浮点值，
 *  \details  则需要在此函数中将下发字符串重新转回浮点值。
 *  \param screen_id 画面ID
 *  \param control_id 控件ID
 *  \param str 文本控件内容
 */
__attribute__((weak)) void NotifyText(uint16 screen_id, uint16 control_id, uint8* str) {}

/*!
 *  \brief  进度条控件通知
 *  \details  调用GetControlValue时，执行此函数
 *  \param screen_id 画面ID
 *  \param control_id 控件ID
 *  \param value 值
 */
void NotifyProgress(uint16 screen_id, uint16 control_id, uint32 value)
{
    // TODO: 添加用户代码
}

/*!
 *  \brief  滑动条控件通知
 *  \details  当滑动条改变(或调用GetControlValue)时，执行此函数
 *  \param screen_id 画面ID
 *  \param control_id 控件ID
 *  \param value 值
 */
void NotifySlider(uint16 screen_id, uint16 control_id, uint32 value) {}

/*!
 *  \brief  仪表控件通知
 *  \details  调用GetControlValue时，执行此函数
 *  \param screen_id 画面ID
 *  \param control_id 控件ID
 *  \param value 值
 */
void NotifyMeter(uint16 screen_id, uint16 control_id, uint32 value)
{
    // TODO: 添加用户代码
}

/*!
 *  \brief  菜单控件通知
 *  \details  当菜单项按下或松开时，执行此函数
 *  \param screen_id 画面ID
 *  \param control_id 控件ID
 *  \param item 菜单项索引
 *  \param state 按钮状态：0松开，1按下
 */
void NotifyMenu(uint16 screen_id, uint16 control_id, uint8 item, uint8 state)
{
    // TODO: 添加用户代码
}

/*!
 *  \brief  选择控件通知
 *  \details  当选择控件变化时，执行此函数
 *  \param screen_id 画面ID
 *  \param control_id 控件ID
 *  \param item 当前选项
 */
void NotifySelector(uint16 screen_id, uint16 control_id, uint8 item) {}

/*!
 *  \brief  定时器超时通知处理
 *  \param screen_id 画面ID
 *  \param control_id 控件ID
 */
void NotifyTimer(uint16 screen_id, uint16 control_id) {}

/*!
 *  \brief  读取用户FLASH状态返回
 *  \param status 0失败，1成功
 *  \param _data 返回数据
 *  \param length 数据长度
 */
void NotifyReadFlash(uint8 status, uint8* _data, uint16 length)
{
    // TODO: 添加用户代码
}

/*!
 *  \brief  写用户FLASH状态返回
 *  \param status 0失败，1成功
 */
void NotifyWriteFlash(uint8 status)
{
    // TODO: 添加用户代码
}

/*!
 *  \brief  读取RTC时间，注意返回的是BCD码
 *  \param year 年（BCD）
 *  \param month 月（BCD）
 *  \param week 星期（BCD）
 *  \param day 日（BCD）
 *  \param hour 时（BCD）
 *  \param minute 分（BCD）
 *  \param second 秒（BCD）
 */
__attribute__((weak)) void NotifyReadRTC(uint8 year, uint8 month, uint8 week, uint8 day, uint8 hour,
                                         uint8 minute, uint8 second)
{
    // uint8 years;
    // uint8 months;
    // uint8 weeks;
    // uint8 days;
    // uint8 hours;
    // uint8 minutes;
    // uint8 sec;

    // sec     = (0xff & (second >> 4)) * 10 + (0xf & second);   // BCD码转十进制
    // years   = (0xff & (year >> 4)) * 10 + (0xf & year);
    // months  = (0xff & (month >> 4)) * 10 + (0xf & month);
    // weeks   = (0xff & (week >> 4)) * 10 + (0xf & week);
    // days    = (0xff & (day >> 4)) * 10 + (0xf & day);
    // hours   = (0xff & (hour >> 4)) * 10 + (0xf & hour);
    // minutes = (0xff & (minute >> 4)) * 10 + (0xf & minute);
}


