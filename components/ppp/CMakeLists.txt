idf_component_register(
    SRCS "ppp.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES nat modem uart esp_driver_uart esp_netif
)