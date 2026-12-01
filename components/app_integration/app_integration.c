#include "app_integration.h"
#include "actions.h"
#include "screens.h"
#include "dc_manager.h"
#include "dc_transport.h"

#include <stdio.h>

#include "esp_log.h"

const char *TAG = "page_actions";

/* 根据 LVGL 对象映射对应的 DaCai 控件编号。 */
static int dc_lvgl_mapping(lv_obj_t *target,
                           uint16_t *page_id,
                           uint16_t *widget_id)
{
    if (target == NULL || page_id == NULL || widget_id == NULL) {
        return -1;
    }

    const char *name = lv_obj_get_name(target);
         
    unsigned int page = 0;
    unsigned int widget = 0;

    char extra;
    if (name == NULL ||
        sscanf(name, "lv_%u_%u%c", &page, &widget, &extra) != 2 ||
        page > UINT16_MAX ||
        widget > UINT16_MAX) {
        ESP_LOGW(TAG, "控件名称无法解析: %s", name != NULL ? name : "(空)");
        return -1;
    }
    
    *page_id = (uint16_t)page;
    *widget_id = (uint16_t)widget;
    ESP_LOGI(TAG, "page:%u, widget:%u", page, widget);

    return 0;
}


void action_btn_clicked(lv_event_t *e)
{
    uint16_t control_id = 0;
    uint16_t page_id = 0;
    lv_obj_t *target = (lv_obj_t *)lv_event_get_target(e);
    if (dc_lvgl_mapping(target, &page_id, &control_id) != 0) {
        return;
    }

    /* 点击事件映射为按下；需要发送弹起时可在释放事件中发送。 */
    int sent = dc_manager_set_button_state(page_id, control_id, DC_BUTTON_PRESSED);
    if (sent < 0) {
        ESP_LOGW(TAG, "按钮帧发送失败: page=%u, widget=%u, result=%d",
                 page_id, control_id, sent);
    }
}


void app_integration_init(void)
{
    /* EEZ 名称表不会自动设置 LVGL 对象名，这里按协议命名规则显式设置。 */
    if (objects.lv_01_01) lv_obj_set_name(objects.lv_01_01, "lv_01_01");
    if (objects.lv_01_02) lv_obj_set_name(objects.lv_01_02, "lv_01_02");
    if (objects.lv_01_03) lv_obj_set_name(objects.lv_01_03, "lv_01_03");
    if (objects.lv_01_04) lv_obj_set_name(objects.lv_01_04, "lv_01_04");
}

void app_integration_set_sender(app_integration_sender_t sender)
{
    dc_transport_set_sender(sender);
}
