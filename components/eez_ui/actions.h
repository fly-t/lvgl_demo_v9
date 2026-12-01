#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void action_btn_refresh_wifi_clicked(lv_event_t * e);
extern void action_btn_wifi_psd_sure(lv_event_t * e);
extern void action_btn_version_clicked(lv_event_t * e);
extern void action_btn_clicked(lv_event_t * e);

typedef void (*eez_button_action_handler_t)(lv_event_t *e);
void eez_ui_set_button_action_handler(eez_button_action_handler_t handler);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/
