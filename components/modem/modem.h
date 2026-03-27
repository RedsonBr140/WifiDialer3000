#pragma once

typedef enum {
    MODEM_COMMAND_MODE,
    MODEM_DATA_MODE
} modem_mode_t;

void modem_set_mode(modem_mode_t mode);
modem_mode_t modem_get_mode(void);

void modem_init(void);