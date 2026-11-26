#ifndef DEBOUNCE_H
#define DEBOUNCE_H

/* Implemented by the debounce_*.c file that matches DEBOUNCE_METHOD in app_config.h. */
void debounce_init(void);
void debounce_poll(void);

#endif /* DEBOUNCE_H */
