#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_SET_TIME = 0
};

// Native global variables

extern int32_t get_var_air_speed();
extern void set_var_air_speed(int32_t value);
extern int32_t get_var_btn_start_statue();
extern void set_var_btn_start_statue(int32_t value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/