#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <stdint.h>

#define DEBOUNCE_METHOD_RAW      1
#define DEBOUNCE_METHOD_TIME     2
#define DEBOUNCE_METHOD_STATE    3
#define DEBOUNCE_METHOD_POLLING  4

#define DEBOUNCE_METHOD          DEBOUNCE_METHOD_POLLING

#define DEBOUNCE_MS              50U
#define POLL_INTERVAL_MS         10U

#if DEBOUNCE_METHOD < DEBOUNCE_METHOD_RAW || DEBOUNCE_METHOD > DEBOUNCE_METHOD_POLLING
#error "Set DEBOUNCE_METHOD in app_config.h to one of the DEBOUNCE_METHOD_* values"
#endif

#endif /* APP_CONFIG_H */
