#include <module.h>
#include <debug.h>

static void uart_init(void) {
    // Initialize UART hardware...
    debug(LOGLEVEL_CRITICAL, "MODULE INIT");
}

MODULE_INIT_PRIO(uart_init, "1");