#ifndef __DUOJI_H
#define __DUOJI_H
#include "stdint.h"
#include "tim.h"
//void DUOJI_PWM_OPEN(TIM_HandleTypeDef* htim,uint32_t Channel);

void DUOJI_PWM_Init(void);
void BELOW_TWO(int angle);
void BELOW_FOUR(int angle);
void BELOW_THREE(int angle);
void DUOJI_LOCATION_INIT(float FOUR);
void BELOW_FIVE(int angle);
void DUOJI_RIGHT(void);
void DUOJI_LEFT(void);
void camera_right(void);
void camera_left(void);
void camera_Lght(void);//让摄像头左转，也就是机械臂右转;
                        void DUOJI_LOCATION_TEST(void);

#endif
