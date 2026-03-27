idf_component_register(
    SRCS "main.c"
    REQUIRES modem uart ppp nat
    PRIV_REQUIRES spi_flash esp_driver_uart
                       #PRIV_REQUIRES spi_flash esp_driver_uart
                       INCLUDE_DIRS "")
