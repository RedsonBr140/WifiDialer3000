#include "ppp.h"
#include "nat.h"
#include "modem.h"

#include "driver/uart.h"
#include "esp_log.h"
#include "esp_netif.h"

#include "netif/ppp/pppos.h"
#include "netif/ppp/ppp.h"
#include "lwip/ip4_napt.h"

#define TAG        "ppp"
#define UART_PORT  UART_NUM_0

static ppp_pcb    *s_ppp     = NULL;
static struct netif s_ppp_netif;

static u32_t ppp_output_cb(ppp_pcb *pcb, const void *data, u32_t len, void *ctx)
{
    return uart_write_bytes(UART_PORT, (const char *)data, len);
}

static void ppp_status_cb(ppp_pcb *pcb, int err_code, void *ctx)
{
    switch (err_code) {

    case PPPERR_NONE: {
        /* PPP is up – restore Wi-Fi as the default route so outbound
         * traffic (from the ESP itself) still reaches the internet. */
        esp_netif_t *wifi = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
        esp_netif_set_default_netif(wifi);

        /* Enable NAT on the PPP local (LAN) address. */
        nat_enable(netif_ip4_addr(&s_ppp_netif)->addr);
        break;
    }

    case PPPERR_USER:
        ESP_LOGI(TAG, "PPP closed by user");
        modem_set_mode(MODEM_COMMAND_MODE);
        break;

    default:
        ESP_LOGE(TAG, "PPP error: %d", err_code);
        modem_set_mode(MODEM_COMMAND_MODE);
        break;
    }
}

void ppp_modem_start(void)
{
    if (s_ppp != NULL) {
        ppp_connect(s_ppp, 0);
        return;
    }

    s_ppp = pppos_create(&s_ppp_netif, ppp_output_cb, ppp_status_cb, NULL);
    if (!s_ppp) {
        ESP_LOGE(TAG, "pppos_create() failed");
        return;
    }

    ip4_addr_t local, remote, dns;
    IP4_ADDR(&local,  10, 0, 0, 1);
    IP4_ADDR(&remote, 10, 0, 0, 2);
    IP4_ADDR(&dns,     8, 8, 8, 8);

    ppp_set_ipcp_ouraddr(s_ppp, &local);
    ppp_set_ipcp_hisaddr(s_ppp, &remote);
    ppp_set_ipcp_dnsaddr(s_ppp, 0, &dns);

    ppp_set_auth(s_ppp, PPPAUTHTYPE_PAP, "user", "pass");
    ppp_set_auth_required(s_ppp, 1);

    ppp_connect(s_ppp, 0);
    ESP_LOGI(TAG, "PPP started");
}

void ppp_modem_stop(void)
{
    if (!s_ppp) return;

    nat_disable_wifi();

    ppp_close(s_ppp, 0);
    ppp_free(s_ppp);
    s_ppp = NULL;
}

void ppp_modem_input(uint8_t *data, int len)
{
    if (s_ppp) {
        pppos_input_tcpip(s_ppp, data, len);
    }
}