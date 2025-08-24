#include "ENCODER.H"
#include "jy901.h"
#include <stdio.h>
#include <math.h>
uint32_t tick=0;
uint8_t q[10];
uint8_t bufff[10];

//四个轮子的观测值，左前左后右后右前
float Encoder_Left_BEFORE,Encoder_Right_BEFORE,Encoder_Left_FRONT,Encoder_Right_FRONT;
float Encoder_Left_BEFORE_pulse=0;

void ENCODER_Init(void)
{
HAL_TIM_Encoder_Start(&htim1,TIM_CHANNEL_ALL);
HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_ALL);
HAL_TIM_Encoder_Start(&htim4,TIM_CHANNEL_ALL);
HAL_TIM_Encoder_Start(&htim5,TIM_CHANNEL_ALL);
}

int Read_Speed(TIM_HandleTypeDef *htim)
{ 
	
	int temp;
	temp=(short)__HAL_TIM_GetCounter(htim);
	__HAL_TIM_SetCounter(htim,0);
	return temp;
	
}
void Read(void)
{
	if(uwTick-tick<10)
	{
		return;
	}
	
	else
	{
		tick=uwTick; 
		Encoder_Left_BEFORE=Read_Speed(&htim3);
		Encoder_Right_BEFORE=Read_Speed(&htim1);
		Encoder_Left_FRONT=Read_Speed(&htim4);
		Encoder_Right_FRONT=Read_Speed(&htim5);
		
	}
}
void READ_1(float *Encoder_Left_BEFORE,float *Encoder_Right_BEFORE,float *Encoder_Left_FRONT,float *Encoder_Right_FRONT)
{
	*Encoder_Left_BEFORE=0;
	*Encoder_Right_BEFORE=0;
	*Encoder_Left_FRONT=0;
	*Encoder_Right_FRONT=0;
	*Encoder_Left_BEFORE=-Read_Speed(&htim3);
	*Encoder_Right_BEFORE=+Read_Speed(&htim1);
	*Encoder_Left_FRONT=+Read_Speed(&htim4);
	*Encoder_Right_FRONT=-Read_Speed(&htim5);
}
void SUM1(void)
{		
	Encoder_Left_BEFORE=Read_Speed(&htim3);
	sprintf((char *)q,"%f    ",Encoder_Left_BEFORE);
	Encoder_Left_BEFORE_pulse=Encoder_Left_BEFORE+Encoder_Left_BEFORE_pulse;	 
	OLED_ShowString(0,0,q,16);
}
//脉冲数1320
void s(float *x1,float *x2,float *x3,float *x4)
{
	READ_1(&Encoder_Left_BEFORE,&Encoder_Right_BEFORE,&Encoder_Left_FRONT,&Encoder_Right_FRONT);
//Encoder_Left_BEFORE=Read_Speed(&htim3);
//Encoder_Right_BEFORE=-Read_Speed(&htim1);
//Encoder_Left_FRONT=-Read_Speed(&htim4);
//Encoder_Right_FRONT= Read_Speed(&htim5);
	
		
	*x1=Encoder_Left_BEFORE+*x1;
	*x2=Encoder_Right_BEFORE+*x2;
	*x3=Encoder_Left_FRONT+*x3;
	*x4=Encoder_Right_FRONT+*x4;
}
//将输入的X1,X2进行处理得到S1,S2，进行等比例改成真实尺寸
//得到的S1,S2单位为cm
//一圈由统计大约1320个脉冲，1个脉冲大约是占360/1320°是3/11°
//轮子直径为6.6cm，一圈周长为

float Encoder_Left_BEFORE_SUM,Encoder_Right_BEFORE_SUM,Encoder_Left_FRONT_SUM,Encoder_Right_FRONT_SUM;
float location_X,location_Y;
float pitch_radia,roll_radia,YAW_radia=0;
//每个轮子在xy的分量
float Real_X1=0,Real_X2=0,Real_X3=0,Real_X4=0;
float Real_Y1=0,Real_Y2=0,Real_Y3=0,Real_Y4=0;
//每个轮子speed值
float s1=0,s2=0,s3=0,s4=0;	
void X1_AND_X2(float *location_X,float *location_y)
{
	
	
//		float S1,S2,S3,S4;
//	  //定义在XY轴的分量++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//	
//		s(&Encoder_Left_BEFORE_SUM,&Encoder_Right_BEFORE_SUM,&Encoder_Left_FRONT_SUM,&Encoder_Right_FRONT_SUM);
//		//得到四个轮子每个轮子的运动距离
//		S1=(float)(Encoder_Left_BEFORE_SUM*0.0157075);//由（（3/11）/360）*6.6*3.1415
//		S2=(float)(Encoder_Right_BEFORE_SUM*0.0157075);//由（（3/11）/360）*6.6*3.1415
//		S3=(float)(Encoder_Left_FRONT_SUM*0.0157075);
//		S4=(float)(Encoder_Right_FRONT_SUM*0.0157075);
		
//		得到偏航角，转化为度
	JY901_GET(&pitch_radia,&roll_radia,&YAW_radia);
	double YAW_radia_double=(double)YAW_radia*(3.14159/180);
		
			//定义速度的增量	
	READ_1(&s1,&s2,&s3,&s4);
	Real_X1=(float)((s1*0.0157075)*cos(YAW_radia_double));
	Real_Y1=(float)((s1*0.0157075)*sin(YAW_radia_double));
	Real_X2=(float)((s2*0.0157075)*cos(YAW_radia_double));
	Real_Y2=(float)((s2*0.0157075)*sin(YAW_radia_double));
	Real_X3=(float)((s3*0.0157075)*cos(YAW_radia_double));
	Real_Y3=(float)((s3*0.0157075)*sin(YAW_radia_double));
	Real_X4=(float)((s4*0.0157075)*cos(YAW_radia_double));
	Real_Y4=(float)((s4*0.0157075)*sin(YAW_radia_double));
			
		
	
	//对每个轮子的距离进行微分，也就是直
	
	
	//建立坐标系，x为开局黑线方向（纵向），y为横向
	*location_X=((Real_X1+Real_X2+Real_X3+Real_X4)/4)+*location_X;
	*location_y=((Real_Y1+Real_Y2+Real_Y3+Real_Y4)/4)+*location_y;
	
}

void X1_AND_X2_ZERO(float *location_X,float *location_y)
{
	*location_X=0;
	*location_y=0;
}
float E1=0,E2=0,E3=0,E4=0;
float READ_E1=0,READ_E2=0,READ_E3=0,READ_E4=0;
//纯速度基数，不带偏航角
void X1_AND_X2_ENCODER(float *location)
{
	READ_1(&E1,&E2,&E3,&E4);
		READ_E1=E1*0.0157075;
		READ_E2=E2*0.0157075;
		READ_E3=E3*0.0157075;
		READ_E4=E4*0.0157075;
	*location=(READ_E1+READ_E2+READ_E3+READ_E4)/4;
	
}
	
	