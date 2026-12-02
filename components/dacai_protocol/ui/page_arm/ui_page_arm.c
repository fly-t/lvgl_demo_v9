#include "ui_page_arm.h"
#include "cmsis_os2.h"
#include "elab_log.h"
#include "hmi_driver.h"
#include "arm_supt_task.h"
#include <stdlib.h>

E_TAG("UI_ARM");



void page_arm_update_ui(void)
{
    // osKernelLock();
    // switch (arm_supt.data->pos) {
    //     case 0: SetTextValue(PAGE_ARM_SUPT_ID, PAGE_ARM_TEXT_POS_ID, (uchar*)"0"); break;
    //     case 1: SetTextValue(PAGE_ARM_SUPT_ID, PAGE_ARM_TEXT_POS_ID, (uchar*)"��"); break;
    //     case 2: SetTextValue(PAGE_ARM_SUPT_ID, PAGE_ARM_TEXT_POS_ID, (uchar*)"��"); break;
    //     case 3: SetTextValue(PAGE_ARM_SUPT_ID, PAGE_ARM_TEXT_POS_ID, (uchar*)"��"); break;
    //     default: break;
    // }

    // SetTextInt32(PAGE_ARM_SUPT_ID, PAGE_ARM_TEXT_SPEED_ID, arm_supt.data->speed, 0, 0);
    // SetTextInt32(PAGE_ARM_SUPT_ID, PAGE_ARM_TEXT_STATUS_ID, arm_supt.data->is_running, 0, 0);
    // osKernelUnlock();
}

void page_arm_btn_cb(uint16_t screen_id, uint16_t control_id, uint8_t state)
{
    // if (screen_id != PAGE_ARM_SUPT_ID) return;

    // switch (control_id) {
    //     case PAGE_ARM_BTN_BREAK_ID: arm_supt.brake(); break;
    //     case PAGE_ARM_BTN_HIGH_ID: arm_supt.high(); break;
    //     case PAGE_ARM_BTN_MID_ID: arm_supt.mid(); break;
    //     case PAGE_ARM_BTN_LOW_ID: arm_supt.low(); break;
    //     case PAGE_ARM_BTN_TEST_ID: switch_auto_arm(state); break;
    //     default: break;
    // }
}




