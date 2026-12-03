#include "update_ui.h"
#include "esp_log.h"
static const char *TAG = "update_ui";

void update_ui_init(void) {
    
}


/**
 * @brief 屏幕实时刷新的数据
 * @return * void
 */
void UpdateUI(void)
{

}


void NotifySetData(uint16_t screen_id, uint16_t widget_id, uint8_t* data, uint16_t length) {
    ESP_LOGI(TAG, "screen_id: %d widget_id: %d data: %s", screen_id, widget_id, data);
    for (int i=0; i<length; i++) {
        ESP_LOGI(TAG, "data[%d]: %02x",  i, data[i]);
    }
}






// void NotifyText(uint16 screen_id, uint16 control_id, uint8* str)
// {
//     ESP_LOGI(TAG, "Text updated: %s", "txt");
// }

// void NotifyReadRTC(uint8 year, uint8 month, uint8 week, uint8 day, uint8 hour, uint8 minute,
//                    uint8 second)
// {
// }
