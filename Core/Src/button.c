#include "button.h"

#include "main.h"

static volatile uint32_t s_irq_count;

/* Called by HAL_GPIO_EXTI_IRQHandler from EXTI1_IRQHandler (stm32f4xx_it.c). */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin == Button_Pin)
  {
    s_irq_count++;
  }
}

bool button_is_pressed(void)
{
  return HAL_GPIO_ReadPin(Button_GPIO_Port, Button_Pin) == GPIO_PIN_RESET;
}

uint32_t button_irq_count(void)
{
  return s_irq_count;
}
