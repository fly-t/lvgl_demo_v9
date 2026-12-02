#include "update_ui.h"
#include "../driver/hmi_user_uart.h"
#include "./page_arm/ui_page_arm.h"
#include "esp_log.h"
#include "esp_log_level.h"
static const char *TAG = "update_ui";

void update_ui_init(void) {
    
}


/**
 * @brief 屏幕实时刷新的数据
 * @return * void
 */
void UpdateUI(void)
{
    page_arm_update_ui();
}




void NotifyButton(uint16 screen_id, uint16 control_id, uint8 state)
{
    page_arm_btn_cb(screen_id, control_id, state);
}

void NotifyText(uint16 screen_id, uint16 control_id, uint8* str)
{
    ESP_LOGI(TAG, "Text updated: %s", "txt");
}

void NotifyReadRTC(uint8 year, uint8 month, uint8 week, uint8 day, uint8 hour, uint8 minute,
                   uint8 second)
{
}
