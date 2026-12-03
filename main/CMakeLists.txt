idf_component_register(
    SRCS main.c
    INCLUDE_DIRS .
    REQUIRES  esp32_p4_platform  wifi_c6 screen_integration dacai_protocol)

idf_component_get_property(LVGL_LIB lvgl__lvgl COMPONENT_LIB)
target_compile_options(
    ${LVGL_LIB} 
    PRIVATE
        -DLV_LVGL_H_INCLUDE_SIMPLE
)
