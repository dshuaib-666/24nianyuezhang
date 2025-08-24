#include "MOTOR.h"
#include "TIM.h"
void PWM_Init(void)
{
 HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_3);//***定时器初始化
 HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_4);//***定时器初始化

 HAL_TIM_PWM_Start(&htim12,TIM_CHANNEL_1);//***定时器初始化
 HAL_TIM_PWM_Start(&htim12,TIM_CHANNEL_2);//***定时器初始化

}

int positive(int num)
{
	if(num>=0)
	{
	return num;
	}
	if(num<0)
	{
	return -num;
	}
}
//采用差数，左边的轮子都一起控制，右边的轮子一起控制
//使用速度环对两侧轮子进行稳定

void MOTOR_LEFT_FRONT(int speed);

void MOTOR_RIGHT_FRONT(int speed);

void MOTOR_LEFT_BELOW(int speed);
void MOTOR_RIGHT_BELOW(int speed);
void MOTOR_COUNTER_LEFT(int speed)
{
	MOTOR_LEFT_FRONT(speed);
	MOTOR_LEFT_BELOW(speed);
}
void MOTOR_COUNTER_RIGHT(int speed)
{ 		MOTOR_RIGHT_BELOW( speed);
		MOTOR_RIGHT_FRONT(speed);
}

void MOTOR_COUNTER_FRONT(int speed)
{
MOTOR_COUNTER_LEFT(speed);
MOTOR_COUNTER_RIGHT(speed);
}

//单个轮子操控，用于速度环控制每个轮子
void MOTOR_LEFT_FRONT(int speed)
{
	if(speed>=0)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, GPIO_PIN_RESET);
	}
	if(speed<0)
	{
		
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, GPIO_PIN_SET);
	}
	__HAL_TIM_SetCompare(&htim12,TIM_CHANNEL_1,positive(speed));
}
void MOTOR_RIGHT_FRONT(int speed)
{
	if(speed>=0)
	{
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11, GPIO_PIN_SET);
	}
	if(speed<0)
	{
		
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11, GPIO_PIN_RESET);
	}
	__HAL_TIM_SetCompare(&htim12,TIM_CHANNEL_2,positive(speed));
}
void MOTOR_LEFT_BELOW(int speed)
{
	if(speed>=0)
	{
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);
	}
	if(speed<0)
	{
		
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET);
	}
	__HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_4,positive(speed));
}
void MOTOR_RIGHT_BELOW(int speed)
{
	if(speed>=0)
	{
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1, GPIO_PIN_RESET);
	}
	if(speed<0)
	{
		
			HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1, GPIO_PIN_SET);
	}
	__HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_3,positive(speed));
}

 void CAR_LOCAT_LEFT(int motor)
 {
			MOTOR_COUNTER_LEFT(-motor)  ;
			MOTOR_COUNTER_RIGHT(motor)     ;
 }
   void CAR_LOCAT_RIGHT(int motor)
 {
			MOTOR_COUNTER_LEFT(motor)  ;
			MOTOR_COUNTER_RIGHT(-motor)     ;
 }
 