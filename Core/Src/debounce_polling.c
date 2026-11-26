#include "app_config.h"

#if DEBOUNCE_METHOD == DEBOUNCE_METHOD_POLLING

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>

#include "button.h"
#include "debounce.h"
#include "main.h"

typedef enum
{
  STATE_RELEASED,
  STATE_MAYBE_PRESSED,
  STATE_PRESSED,
  STATE_MAYBE_RELEASED,
} debounce_state_t;

static debounce_state_t s_state = STATE_RELEASED;
static uint32_t s_state_since_ms;
static uint32_t s_last_poll_ms;
static uint32_t s_pressed_count;

/* Returns true once per debounced press. */
static bool update_state(bool is_pressed, uint32_t now)
{
  switch (s_state)
  {
  case STATE_RELEASED:
    if (is_pressed)
    {
      s_state = STATE_MAYBE_PRESSED;
      s_state_since_ms = now;
    }
    return false;

  case STATE_MAYBE_PRESSED:
    if (!is_pressed)
    {
      s_state = STATE_RELEASED;
      return false;
    }
    if (now - s_state_since_ms < DEBOUNCE_MS)
    {
      return false;
    }
    s_state = STATE_PRESSED;
    return true;

  case STATE_PRESSED:
    if (!is_pressed)
    {
      s_state = STATE_MAYBE_RELEASED;
      s_state_since_ms = now;
    }
    return false;

  case STATE_MAYBE_RELEASED:
    if (is_pressed)
    {
      s_state = STATE_PRESSED;
    }
    else if (now - s_state_since_ms >= DEBOUNCE_MS)
    {
      s_state = STATE_RELEASED;
    }
    return false;
  }
  return false;
}

void debounce_init(void)
{
  HAL_NVIC_DisableIRQ(Button_EXTI_IRQn);
  printf("Task 4: polling every %" PRIu32 " ms, EXTI disabled. Press the button.\r\n",
         (uint32_t)POLL_INTERVAL_MS);
}

void debounce_poll(void)
{
  const uint32_t now = HAL_GetTick();
  if (now - s_last_poll_ms < POLL_INTERVAL_MS)
  {
    return;
  }
  s_last_poll_ms = now;

  if (update_state(button_is_pressed(), now))
  {
    s_pressed_count++;
    printf("Pressed: %" PRIu32 "\r\n", s_pressed_count);
  }
}

#endif
