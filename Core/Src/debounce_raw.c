#include "app_config.h"

#if DEBOUNCE_METHOD == DEBOUNCE_METHOD_RAW

#include <inttypes.h>
#include <stdio.h>

#include "button.h"
#include "debounce.h"

static uint32_t s_last_printed;

void debounce_init(void)
{
  printf("Task 1: raw FALLING interrupts. Press the button.\r\n");
}

void debounce_poll(void)
{
  const uint32_t current = button_irq_count();
  if (current == s_last_printed)
  {
    return;
  }
  printf("Interrupts: %" PRIu32 " (+%" PRIu32 ")\r\n", current, current - s_last_printed);
  s_last_printed = current;
}

#endif
