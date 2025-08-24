#include "LASER.h "
#include "gpio.h"

void LASER_ON(void)
{
	HAL_GPIO_WritePin(laser_GPIO_Port, laser_Pin, GPIO_PIN_SET);

}
void LASER_OFF(void)
{
	HAL_GPIO_WritePin(laser_GPIO_Port, laser_Pin, GPIO_PIN_RESET);
}
