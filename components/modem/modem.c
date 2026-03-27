#include "modem.h"

static modem_mode_t current_mode = MODEM_COMMAND_MODE;

void modem_set_mode(modem_mode_t mode) {
    current_mode = mode;
}

modem_mode_t modem_get_mode(void) {
    return current_mode;
}

void modem_init(void) {
    current_mode = MODEM_COMMAND_MODE;
}