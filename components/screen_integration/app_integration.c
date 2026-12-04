#include "app_integration.h"
#include "dc_transport_user.h"

#include "esp_log.h"
const char *TAG = "app_integration";

#include "screen_widget_reg.h"


void app_integration_init(void)
{
    /* EEZ 名称表不会自动设置 LVGL 对象名，这里按协议命名规则显式设置。 */
    screen_widget_main_register();
}

void app_integration_set_sender(app_integration_sender_t sender)
{
    dc_transport_set_sender(sender);
}

void app_integration_receiver(uint8_t *data, uint16_t length){
    dc_receiver(data, length);
}

