#ifndef __GRAYSCAL_ESTIMATE_H
#define __GRAYSCAL_ESTIMATE_H
#include "gpio.h"
#define Grayscal_1 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_13)
#define Grayscal_2 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_12)
#define Grayscal_3 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_10)
#define Grayscal_4 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_8)
#define Grayscal_5 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_7)
#define Grayscal_6 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1)
#define Grayscal_7 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0)
#define Grayscal_8 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_5)
#define Grayscal_9 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_4)
#define Grayscal_10 HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7)
#define Grayscal_11 HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4)
#define Grayscal_12 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_0)
#define Grayscal_13 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_1)
#define Grayscal_14 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_3)
#define Grayscal_15 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_2)
#define Grayscal_16 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_1)
#define Grayscal_17 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_0)
#define Grayscal_18 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_2)
#define Grayscal_19 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_3)

#define BREAK SET
#define OTHER RESET
int Grayscal_distance_GET(void);
#endif
