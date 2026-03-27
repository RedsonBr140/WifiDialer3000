#pragma once
#include <stdint.h>

/**
 * @brief Parse and execute a single AT command line (without CR/LF).
 *        Writes the response directly to UART_NUM_0.
 *
 * @param line  Raw bytes of the command (not NUL-terminated).
 * @param len   Number of bytes in @p line.
 */
void uart_handle_at_command(uint8_t *line, int len);

/**
 * @brief FreeRTOS task: reads UART bytes, echoes in command mode,
 *        dispatches AT commands, and feeds PPP in data mode.
 *        Pass NULL as the task parameter.
 */
void uart_rx_task(void *pv);