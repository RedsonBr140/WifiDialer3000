#include "modem.h"
#include "uart.h"
#include "wifi_provisioner.h"

#include "driver/uart.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "lwip/sockets.h"
#include "lwip/inet.h"

#define TAG      "main"
#define UART_PORT UART_NUM_0
#define BUF_SIZE  8192

/* ------------------------------------------------------------------ */
/* Entry point                                                          */
/* ------------------------------------------------------------------ */
void app_main(void)
{
    ESP_ERROR_CHECK(esp_netif_init());

    /* ---- Wi-Fi provisioning ---- */
    wifi_prov_config_t config = WIFI_PROV_DEFAULT_CONFIG();
    config.ap_ssid = "MyDevice-Setup";

    ESP_ERROR_CHECK(wifi_prov_start(&config));
    wifi_prov_wait_for_connection(portMAX_DELAY);
    ESP_LOGI(TAG, "Wi-Fi connected");

    esp_netif_t       *wifi = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    esp_netif_ip_info_t ip;
    esp_netif_get_ip_info(wifi, &ip);
    ESP_LOGI(TAG, "Wi-Fi IP: " IPSTR, IP2STR(&ip.ip));
    esp_netif_set_default_netif(wifi);

    /* ---- UART init ---- */
    uart_config_t uart_cfg = {
        .baud_rate  = 921600,
        .data_bits  = UART_DATA_8_BITS,
        .parity     = UART_PARITY_DISABLE,
        .stop_bits  = UART_STOP_BITS_1,
        .flow_ctrl  = UART_HW_FLOWCTRL_DISABLE,
    };

    uart_driver_install(UART_PORT, BUF_SIZE * 2, BUF_SIZE * 2, 0, NULL, 0);
    uart_param_config(UART_PORT, &uart_cfg);

    xTaskCreate(uart_rx_task, "uart_rx", 4096, NULL, 10, NULL);

    ESP_LOGI(TAG, "--- ESP32 PPP modem ready ---");
}