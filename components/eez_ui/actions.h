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
extern void action_slidebar_changed(lv_event_t * e);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/