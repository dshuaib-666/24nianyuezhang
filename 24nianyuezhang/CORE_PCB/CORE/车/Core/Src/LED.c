#include "LED.h"

#include "gpio.h"
void LED_ON(void)
{
		  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_SET);

}

void LED_OFF(void)
{
	HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);

}

void LED_TOGGLE(void)
{
       HAL_GPIO_TogglePin(GPIOE, GPIO_PIN_5);
}
