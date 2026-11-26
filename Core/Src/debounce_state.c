#include "app_config.h"

#if DEBOUNCE_METHOD == DEBOUNCE_METHOD_STATE

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#include "button.h"
#include "debounce.h"
#include "main.h"

static uint32_t s_last_seen;
static uint32_t s_last_event_ms;
static bool s_event_pending;
static bool s_is_held;
static uint32_t s_pressed_count;

void debounce_init(void)
{
  printf("Task 3: state-based debounce, %" PRIu32 " ms quiet window. Press the button.\r\n",
         (uint32_t)DEBOUNCE_MS);
}

void debounce_poll(void)
{
  const uint32_t now = HAL_GetTick();
  const uint32_t current = button_irq_count();
  if (current != s_last_seen)
  {
    s_last_seen = current;
    s_last_event_ms = now;
    s_event_pending = true;
  }

  /* Trust the pin level only after the contacts have been quiet for DEBOUNCE_MS. */
  if (now - s_last_event_ms < DEBOUNCE_MS)
  {
    return;
  }

  const bool is_pressed = button_is_pressed();
  if (s_event_pending && is_pressed && !s_is_held)
  {
    s_pressed_count++;
    printf("Pressed: %" PRIu32 " | raw interrupts: %" PRIu32 "\r\n", s_pressed_count, current);
  }
  s_is_held = is_pressed;
  s_event_pending = false;
}

#endif
