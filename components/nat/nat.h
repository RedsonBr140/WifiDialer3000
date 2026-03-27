#pragma once

#include "lwip/ip_addr.h"

/**
 * @brief Enable IP NAT on the given IPv4 address (host byte order).
 *        Typically called with the PPP local address once the link is up.
 */
void nat_enable(uint32_t addr);

/**
 * @brief Disable NAT on the Wi-Fi STA interface.
 *        Call before tearing down PPP so routing state is cleaned up.
 */
void nat_disable_wifi(void);