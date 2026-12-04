idf_component_register(
    SRCS 
    "app_integration.c"
    "screen_widget_reg.c"
    "ui_rx_bind.c"
    "ui_tx_bind.c"
    "tools.c"
    INCLUDE_DIRS "."
    REQUIRES eez_ui dacai_protocol
    WHOLE_ARCHIVE
)
