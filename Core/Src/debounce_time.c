#include "app_config.h"

#if DEBOUNCE_METHOD == DEBOUNCE_METHOD_TIME

#include <inttypes.h>
#include <stdio.h>

#include "button.h"
#include "debounce.h"
#include "main.h"

static uint32_t s_last_seen;
static uint32_t s_last_accepted_ms;
static uint32_t s_accepted_count;

void debounce_init(void)
{
  printf("Task 2: time-based debounce, %" PRIu32 " ms. Press the button.\r\n", (uint32_t)DEBOUNCE_MS);
}

void debounce_poll(void)
{
  const uint32_t current = button_irq_count();
  if (current == s_last_seen)
  {
    return;
  }
  s_last_seen = current;

  const uint32_t now = HAL_GetTick();
  if (now - s_last_accepted_ms < DEBOUNCE_MS)
  {
    return;
  }
  s_last_accepted_ms = now;
  s_accepted_count++;
  printf("Accepted: %" PRIu32 " | raw interrupts: %" PRIu32 "\r\n", s_accepted_count, current);
}

#endif
