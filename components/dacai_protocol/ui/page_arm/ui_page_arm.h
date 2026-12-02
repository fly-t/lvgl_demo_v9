#ifndef __UI_PAGE_ARM_H__
#define __UI_PAGE_ARM_H__
// Auther: Tengfei
// Date: 2024-11-29
// Description: arm page
#include <stdint.h>

#define PAGE_ARM_SUPT_ID 4

/* ---------------------- Text ---------------------- */
#define PAGE_ARM_TEXT_SPEED_ID  2
#define PAGE_ARM_TEXT_POS_ID    5
#define PAGE_ARM_TEXT_STATUS_ID 6

void page_arm_update_ui(void);


/* ---------------------- Button ---------------------- */
#define PAGE_ARM_BTN_1_ID 1
#define PAGE_ARM_BTN_2_ID 1
#define PAGE_ARM_BTN_3_ID 1
#define PAGE_ARM_BTN_4_ID 1


void page_arm_btn_cb(uint16_t screen_id, uint16_t control_id, uint8_t state);


/* ---------------------- Keyboard ---------------------- */


#endif   // __UI_PAGE_ARM_H__
