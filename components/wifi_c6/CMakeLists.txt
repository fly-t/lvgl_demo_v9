idf_component_register(SRCS "wifi_c6.c"
                       INCLUDE_DIRS "."
                       REQUIRES esp_netif esp_wifi esp_wifi_remote
                       PRIV_REQUIRES esp_event nvs_flash freertos)
