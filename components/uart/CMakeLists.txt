idf_component_register(
    SRCS "uart.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES esp_driver_uart ppp modem esp_netif
)