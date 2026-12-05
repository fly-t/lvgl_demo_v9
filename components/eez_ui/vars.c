/**
 * @file vars.c
 * @brief 
 * @author Tengfei Zhang (izhangtengfei@163.com)
 * @version 1.0
 * @date 2026-12-04 
 * 
 * @copyright Copyright (c) 2026  Tengfei Zhang All rights reserved
 * 
 * @par 修改日志:
 * <table>
 * <tr><th>Date       <th>Version <th>Author  <th>Description
 * <tr><td>2026-12-04 <td>1.0     <td>tengfei     <td>vars
 * </table>
 */
#include "vars.h"

int32_t air_speed;

int32_t get_var_air_speed() {
    return air_speed;
}

void set_var_air_speed(int32_t value) {
    air_speed = value;
}

int32_t btn_start_statue;

int32_t get_var_btn_start_statue() {
    return btn_start_statue;
}

void set_var_btn_start_statue(int32_t value) {
    btn_start_statue = value;
}


