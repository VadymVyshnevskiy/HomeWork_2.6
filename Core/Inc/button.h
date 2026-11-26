#ifndef BUTTON_H
#define BUTTON_H

#include <stdbool.h>
#include <stdint.h>

bool button_is_pressed(void);
uint32_t button_irq_count(void);

#endif /* BUTTON_H */
