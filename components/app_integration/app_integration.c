#include "app_integration.h"

#include "actions.h"
#include "screens.h"
#include "dc_manager.h"
#include "dc_transport.h"

/* 根据 LVGL 对象映射对应的 DaCai 控件编号。 */
static int dc_button_mapping(lv_obj_t *target, uint16_t *control_id)
{
    if (target == objects.lv_1) {
        *control_id = 1;
    } else if (target == objects.lv_2) {
        *control_id = 2;
    } else if (target == objects.lv_3) {
        *control_id = 3;
    } else if (target == objects.lv_4) {
        *control_id = 4;
    } else {
        return 0;
    }

    return 1;
}

static void on_button_clicked(lv_event_t *event)
{
    uint16_t control_id;
    lv_obj_t *target = lv_event_get_target(event);
    if (!dc_button_mapping(target, &control_id)) {
        return;
    }

    /* 点击事件映射为按下状态。 */
    (void)dc_manager_set_button_state(1, control_id, DC_BUTTON_PRESSED);
}

void app_integration_init(void)
{
    eez_ui_set_button_action_handler(on_button_clicked);
}

void app_integration_set_sender(app_integration_sender_t sender)
{
    dc_transport_set_sender(sender);
}
