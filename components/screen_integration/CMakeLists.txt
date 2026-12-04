idf_component_register(
    SRCS 
    "app_integration.c"
    "screen_1.c"
    "ui_bind.c"
    "tools.c"
    "action_bind.c"
    INCLUDE_DIRS "."
    REQUIRES eez_ui dacai_protocol
    WHOLE_ARCHIVE
)
