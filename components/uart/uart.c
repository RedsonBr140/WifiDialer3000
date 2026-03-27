#include "uart.h"
#include "ppp.h"
#include "modem.h"

#include "driver/uart.h"
#include "esp_log.h"
#include "esp_netif.h"

#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define TAG           "uart"
#define UART_PORT     UART_NUM_0
#define BUF_SIZE      4096

#define UART_WRITE(msg) uart_write_bytes(UART_PORT, (msg), strlen(msg))

void uart_handle_at_command(uint8_t *line, int len)
{
    char cmd[64];
    int  copy = len < 63 ? len : 63;

    memcpy(cmd, line, copy);
    cmd[copy] = '\0';

    for (int i = 0; cmd[i]; i++)
        cmd[i] = toupper((unsigned char)cmd[i]);

    if (strncmp(cmd, "AT", 2) != 0) {
        UART_WRITE("\r\nERROR\r\n");
        return;
    }

    char *args = cmd + 2;

    /* Bare "AT" */
    if (*args == '\0') {
        UART_WRITE("\r\nOK\r\n");
        return;
    }

    /* ATD – dial / enter data mode */
    if (strncmp(args, "D", 1) == 0) {
        UART_WRITE("\r\nCONNECT 115200\r\n");
        modem_set_mode(MODEM_DATA_MODE);
        ppp_modem_start();

        /* Keep Wi-Fi as the default route. */
        esp_netif_t *wifi = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
        esp_netif_set_default_netif(wifi);
        return;
    }

    /* ATH – hang up */
    if (strcmp(args, "H") == 0) {
        ppp_modem_stop();
        UART_WRITE("\r\nOK\r\n");
        return;
    }

    UART_WRITE("\r\nERROR\r\n");
}

void uart_rx_task(void *pv)
{
    uint8_t *buf = malloc(BUF_SIZE);
    char     line[128];
    int      pos = 0;

    while (1) {
        int len = uart_read_bytes(UART_PORT, buf, BUF_SIZE, 20 / portTICK_PERIOD_MS);
        if (len <= 0) continue;

        if (modem_get_mode() == MODEM_COMMAND_MODE) {
            for (int i = 0; i < len; i++) {
                char c = buf[i];
                uart_write_bytes(UART_PORT, &c, 1); /* echo */

                if (c == '\r') {
                    if (pos > 0) {
                        uart_handle_at_command((uint8_t *)line, pos);
                        pos = 0;
                    }
                } else if (c != '\n') {
                    if (pos < (int)sizeof(line) - 1)
                        line[pos++] = c;
                }
            }
        } else {
            ppp_modem_input(buf, len);
        }
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}