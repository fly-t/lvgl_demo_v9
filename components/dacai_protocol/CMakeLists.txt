set(DACAI_SRCS
    "dacai_task.c"
    "driver/cmd_queue.c"
    "driver/dacai_main.c"
    "driver/dc_transport.c"
    "driver/hmi_driver.c"
    "driver/hmi_user_uart.c"
    "ui/update_ui.c"
)

# 以下文件仍依赖 STM32 / CMSIS-RTOS2 / eLab 头文件，移植到 ESP-IDF 后再按需启用：
#   "driver/ulitity.c"              (依赖 cmsis_os2.h)
#   "ui/update_ui.c"                (调用 page_arm)
#   "ui/page_arm/ui_page_arm.c"     (依赖 cmsis_os2.h, elab_log.h, arm_supt_task.h)

set(DACAI_INCLUDE_DIRS
    "."
    "driver"
    "ui"
    # "ui/page_arm"
)

idf_component_register(
    SRCS
        ${DACAI_SRCS}
    INCLUDE_DIRS
        ${DACAI_INCLUDE_DIRS}
    REQUIRES
        freertos
    PRIV_REQUIRES
        log
    WHOLE_ARCHIVE
)
