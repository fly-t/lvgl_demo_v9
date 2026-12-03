#include "ui_bind.h"
#include "misc/lv_types.h"
#include "screens.h"
#include "tools.h"


#include "esp_log.h"
#include "widgets/label/lv_label.h"
#include <stddef.h>


typedef void (*ui_widget_handler_t)(const uint8_t *data, uint16_t length);



void NotifySetData(uint16_t screen_id, uint16_t widget_id, uint8_t *data, uint16_t length) {


    lv_obj_t *obj;
    if (id_to_lvgl_obj(screen_id, widget_id, &obj) != 0) {
        ESP_LOGE(TAG, "unhandled screen_id=%u widget_id=%u len=%u", screen_id, widget_id, length);
        return;
    }

    lv_label_set_text(obj, (char*)data);
    

    ESP_LOGI(TAG, "handled screen_id=%u widget_id=%u len=%u", screen_id, widget_id, length);
}
