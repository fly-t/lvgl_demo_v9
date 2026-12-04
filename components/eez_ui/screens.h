#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_WIFI = 2,
    SCREEN_ID_SYSTEM = 3,
    _SCREEN_ID_LAST = 3
};

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *wifi;
    lv_obj_t *system;
    lv_obj_t *obj0;
    lv_obj_t *obj1;
    lv_obj_t *btn_wlan;
    lv_obj_t *obj2;
    lv_obj_t *btn_ble;
    lv_obj_t *obj3;
    lv_obj_t *btn_version;
    lv_obj_t *lab_version;
    lv_obj_t *line_dev;
    lv_obj_t *btn_dev;
    lv_obj_t *lv_01_01;
    lv_obj_t *lv_01_02;
    lv_obj_t *obj4;
    lv_obj_t *lv_01_55;
    lv_obj_t *lv_01_03;
    lv_obj_t *obj5;
    lv_obj_t *lv_01_56;
    lv_obj_t *lv_01_57;
    lv_obj_t *lv_01_58;
    lv_obj_t *lv_01_59;
    lv_obj_t *lv_01_60;
    lv_obj_t *lv_01_61;
    lv_obj_t *lv_01_62;
    lv_obj_t *lv_01_63;
    lv_obj_t *lv_01_64;
    lv_obj_t *lv_01_65;
    lv_obj_t *lv_01_66;
    lv_obj_t *lv_01_67;
    lv_obj_t *lv_01_04;
    lv_obj_t *obj6;
    lv_obj_t *slid_oxy_speed_mode;
    lv_obj_t *oxy_speed_dot1;
    lv_obj_t *oxy_speed_dot2;
    lv_obj_t *oxy_speed_dot3;
    lv_obj_t *slid_oxy_press_mode;
    lv_obj_t *press_dot1;
    lv_obj_t *press_dot2;
    lv_obj_t *press_dot3;
    lv_obj_t *press_dot4;
    lv_obj_t *press_dot5;
    lv_obj_t *obj7;
    lv_obj_t *obj8;
    lv_obj_t *obj9;
    lv_obj_t *obj10;
    lv_obj_t *panl_wifi_list;
    lv_obj_t *obj11;
    lv_obj_t *obj12;
    lv_obj_t *panel_wifi_item_list;
    lv_obj_t *panel_input_wifi_psd;
    lv_obj_t *lab_wifi_ssid;
    lv_obj_t *textarea_wifi_psd;
    lv_obj_t *btn_wifi_psd_sure;
    lv_obj_t *obj13;
    lv_obj_t *btn_refresh_wifi;
    lv_obj_t *label_refresh_wifi;
    lv_obj_t *obj14;
    lv_obj_t *keyboard;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();

void create_screen_wifi();
void tick_screen_wifi();

void create_screen_system();
void tick_screen_system();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/