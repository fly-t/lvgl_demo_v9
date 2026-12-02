#ifndef __DACAI_MAIN_H__
#define __DACAI_MAIN_H__
// Auther: Tengfei
// Date: 2024-11-28
// Description: 大彩线程入口函数
#include <stdint.h>
#include "hmi_driver.h"
extern uint8_t cmd_buffer[CMD_MAX_SIZE];   // 指令缓存

void dacai_task_entry(void* argument);
void dacai_socket_receive(const uint8_t *data, uint16_t length);


#endif   // __DACAI_MAIN_H__
