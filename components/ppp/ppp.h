#pragma once

#include "lwip/netif.h"
#include "netif/ppp/ppp.h"

/**
 * @brief Start PPP. Creates the PCB on first call, reconnects on subsequent calls.
 */
void ppp_modem_start(void);

/**
 * @brief Cleanly close and free the PPP session.
 */
void ppp_modem_stop(void);

/**
 * @brief Feed raw bytes received from the UART into the PPP stack.
 *        Call this from the UART RX task when in data mode.
 */
void ppp_modem_input(uint8_t *data, int len);