#include "nat.h"

#include "esp_log.h"
#include "esp_netif.h"
#include "lwip/ip4_napt.h"
#include "lwip/lwip_napt.h"

#define TAG "nat"

void nat_enable(uint32_t addr)
{
#if IP_NAPT
    ip_napt_enable(addr, 1);
    ESP_LOGI(TAG, "NAT enabled on " IPSTR, IP2STR((ip4_addr_t *)&addr));
#else
    ESP_LOGW(TAG, "IP_NAPT not compiled in – NAT skipped");
#endif
}

void nat_disable_wifi(void)
{
#if IP_NAPT
    esp_netif_t *wifi = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    if (!wifi) return;

    esp_netif_ip_info_t ip;
    esp_netif_get_ip_info(wifi, &ip);
    ip_napt_enable(ip.ip.addr, 0);
    ESP_LOGI(TAG, "NAT disabled on Wi-Fi STA");
#endif
}