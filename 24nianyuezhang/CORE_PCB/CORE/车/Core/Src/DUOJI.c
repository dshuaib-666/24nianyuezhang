#include "DUOJI.h"
#include "RTE_Components.h"             // Component selection
#include "tim.h"
#include "gpio.h"
#include "stdint.h"

//void DUOJI_PWM_OPEN(TIM_HandleTypeDef* htim,uint32_t Channel)
//{
//	HAL_TIM_PWM_Start(&htim,Channel);//***定时器初始化

//}
int d1=0,d2=0;//计时
extern uint8_t duoji;
extern uint8_t j1;
void DUOJI_PWM_Init(void)
{

	HAL_TIM_PWM_Start(&htim13,TIM_CHANNEL_1);//舵机4，是从上往下第一个

	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_3);//***定时器初始化
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_4);//***定时器初始化
	
	//从上往下四五
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);//***定时器初始化
	HAL_TIM_PWM_Start(&htim10,TIM_CHANNEL_1);//***定时器初始化
	
}
//操控从下往上第二个
//50是垂直与地面向下//250是垂直与地面向下
//是180舵机
//插从上往下第二个（PA2）
//angle180竖直向上90平放
//angle》=90
void BELOW_TWO(int angle)
{
	float com;
	com= angle*(10/9)+50;                                                                                                                                                                                                                                                                                                                              
	__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_3,com);

}
//操控从下往上第一个
//50是垂直与地面向下//250是【=垂直与地面向下
//是270舵机
//插从上往下第一个（最右上角的第一个）
//135是正中间，往上是向左边
//50是正右边220正左边范围50-220
void BELOW_ONE(int angle)
{
	int com;
	com= angle*20/27+50;                                                                                                                                                                                                                                                                                                                              
	__HAL_TIM_SetCompare(&htim13,TIM_CHANNEL_1,com);

}
//小于135后仰
void BELOW_THREE(int angle)
{	float com;
	com= angle*(10/9)+50;                                                                                                                                                                                                                                                                                                                              
	__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_4,com);

}
//从下往上第四个，接的舵机口从上往下第五个，是PB8,是tim10_ch1
//80是水平了，越小越低

//angle》80放下的时候
void BELOW_FOUR(int angle)
{
	float com;
	com= angle*(10/9)+50;                                                                                                                                                                                                                                                                                                                              
	__HAL_TIM_SetCompare(&htim10,TIM_CHANNEL_1,com);
}
	//110是完全张开，120是内夹，175是夹紧
//从下往上第五个，控制夹，接的舵机口从上往下第四个，是PA5,是tim2_ch1
void BELOW_FIVE(int angle)
{
	float com;
	com= angle*(10/9)+50;                                                                                                                                                                                                                                                                                                                              
	__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_1,com);
}
float FOUR1=0;
void DUOJI_LOCATION_INIT(float FOUR)
{//f1=135,f2=180,f3=180,f4=50,f5=175
	BELOW_ONE(135);
	BELOW_TWO(180);
	BELOW_THREE(180);
//4不可以超出150，会撞
	//40是正向水平
	
	// BELOW_FOUR(40-FOUR);
	//40往上是后仰
	
	 //BELOW_FOUR(50-FOUR);
	FOUR1=50-(FOUR)/2;
	
	BELOW_FOUR(FOUR1);
	FOUR1=0;
	BELOW_FIVE(175);
	//这个需要测试
	//f1=135,f2=180,f3=180,f4=50,f5=175
}	
        void DUOJI_LOCATION_TEST(void)
{//f1=135,f2=180,f3=180,f4=50,f5=175
	BELOW_ONE(135);
	BELOW_TWO(180);
	BELOW_THREE(180);
//4不可以超出150，会撞
	//40是正向水平
	
	// BELOW_FOUR(40-FOUR);
	//40往上是后仰
	

	
	BELOW_FOUR(50);

	BELOW_FIVE(175);
	//这个需要测试
	//f1=135,f2=180,f3=180,f4=50,f5=175
}	
float f1=135,f2=180,f3=170,f4=40,f5=130;//开端是这些数据
void DUOJI_RIGHT(void)
{
	//f1=135,f2=180,f3=170,f4=40,f5=110;//开端是这些数据
	d1++;
	if(f1>50&&d1<300){f1--;BELOW_ONE(f1);
	BELOW_TWO(f2);
	BELOW_THREE(f3);
	BELOW_FOUR(f4);
    BELOW_FIVE(f5);}
	//f1=50,f2=180,f3=170,f4=40,f5=110
	if(d1>=300&&d1<=600)
	{	BELOW_ONE(f1);
	if(f2>90){f2--;BELOW_TWO(f2);}
	if(f3>135){f3--;BELOW_THREE(f3);}
	if(f4<85){f4++;BELOW_FOUR(f4);}
	BELOW_FIVE(f5);}
	
	//f1=50,f2=90,f3=135,f4=85,f5=175
	if(d1>600&&d1<800)
	{BELOW_ONE(f1);BELOW_TWO(f2);BELOW_THREE(f3);BELOW_FOUR(f4);
	if(f5<175){f5++; BELOW_FIVE(f5);}}
	
	if(d1>800&&d1<=1100)//f4不要动，
	{
		BELOW_ONE(f1);
		if(f2<180){f2++;BELOW_TWO(f2);if(f3<180){f3++;}if(f3>=180&&f4>=50){f4--;}}
							

		BELOW_THREE(f3);
		BELOW_FOUR(f4);
		BELOW_FIVE(f5);
	}
	//f1=50,f2=180,f3=180,f4=50,f5=175
	if(d1>1100)
	{	if(f1<135){f1++;BELOW_ONE(f1);}
		BELOW_TWO(f2);
		BELOW_THREE(f3);
		BELOW_FOUR(f4);
		BELOW_FIVE(f5);
	}
	if(d1>1400)
	{	duoji =3;//当结束后
		j1=4;//进入下一段循迹
	}
	//f1=135,f2=180,f3=180,f4=50,f5=175
	//这个时候要让机械臂下来，f1不变，f
//	if(d1>600&&)
//	{
//	BELOW_ONE(50);
//	BELOW_TWO(90);
//		//BELOW_TWO(135);
//	BELOW_THREE(135);
//	 BELOW_FOUR(85);
//	BELOW_FIVE(175);}


}


	
	

//	if(d1>900)
//	BELOW_ONE(135);
//	BELOW_TWO(180);
//	BELOW_THREE(170);
//	BELOW_FOUR(40);
//	BELOW_FIVE(110);
	
//	if(d1>300&d1<=600)
//	{d1++;

//	}
//	if(d1<=300)
//	{
//		d1++;
//	BELOW_ONE(135);
//	BELOW_TWO(180);
//	BELOW_THREE(170);
//	BELOW_FOUR(40);
//	BELOW_FIVE(110);//这个需要测试
//	}
	
	
	//这个需要测试
	
int d3=50,d4=180,d5=180,d6=50,d7=175;
int time3=0;
void DUOJI_LEFT(void)
{//f1=50,f2=180,f3=180,f4=50,f5=175
			time3++;
		if(time3<600)
	{
						if(d3<200){	d3=d3+1;}
						BELOW_ONE(d3);
						
						BELOW_TWO(d4);
						BELOW_THREE(d5);
						BELOW_FOUR(d6);
						BELOW_FIVE(d7);}
	
	//f1=220,f2=180,f3=180,f4=50,f5=175
						
	if(time3>=600&time3<800)
	{
		
		if(d4>120){d4--;}
		//if(d5>180){d5--;}
		if(d6<90){d6++;}
						BELOW_ONE(d3);
						BELOW_TWO(d4);
						BELOW_THREE(d5);
						BELOW_FOUR(d6);
						BELOW_FIVE(d7);
	}	
		if(time3>800&&time3<1100)
		{
				if(d7>150){d7--;}
						BELOW_ONE(d3);
						BELOW_TWO(d4);
						BELOW_THREE(d5);
						BELOW_FOUR(d6);
						BELOW_FIVE(d7);
		}//f1=220,f2=120,f3=150,f4=90,f5=130
		
		
		if(time3>1100)
		{
					if(d4<175)  {d4++;}
						
						BELOW_ONE(d3);
						BELOW_TWO(d4);
						BELOW_THREE(d5);
						BELOW_FOUR(d6);
						BELOW_FIVE(d7);
			
		
		}
		if(time3>1400)     {
		if(d3>130){d3--;}
		
						BELOW_ONE(d3);
						BELOW_TWO(d4);
						BELOW_THREE(d5);
						BELOW_FOUR(d6);
						BELOW_FIVE(d7);
		}
		if(time3>1700)
		{
		j1=18;			
		}
//	if(d2<=300)
//	{
//	d2++;
//	BELOW_ONE(135);
//	BELOW_TWO(180);
//	BELOW_THREE(170);
//	BELOW_FOUR(40);
//	BELOW_FIVE(175);
//	}
//	if(d2>300&&d2<600)
//	{d2++;
//	BELOW_ONE(220);
//	BELOW_TWO(90);
//	BELOW_THREE(135);
//	BELOW_FOUR(90);
//	BELOW_FIVE(175);
//	}
//		if(d2>600)
//		{BELOW_ONE(220);
//	BELOW_TWO(180);
//	BELOW_THREE(135);
//	 BELOW_FOUR(90);
//	BELOW_FIVE(110);}//这个需要测试}
}
void camera_right(void)//让摄像头右转，也就是机械臂左转
{
	//f1=135,f2=180,f3=180,f4=50,f5=175
	BELOW_ONE(220);
	BELOW_TWO(180);
	BELOW_THREE(180);
	 BELOW_FOUR(50);
	BELOW_FIVE(175);

}
float l1=135,l2=180,l3=180,l4=50,l5=175;
void camera_left(void)//让摄像头左转，也就是机械臂右转
{
	//f1=50,f2=180,f3=180,f4=50,f5=175
	
	if(l1>50){
		l1=l1-0.5;
		//l1--;
			BELOW_ONE(l1);
	
			}
	

			BELOW_TWO(180);
			BELOW_THREE(180);
			BELOW_FOUR(50);
			BELOW_FIVE(175);

}
int u1=220,u2=90,u3=150,u4=90,u5=150;
int time5=0;
void camera_Lght(void)//让摄像头左转，也就是机械臂右转
{
//f1=220,f2=90,f3=150,f4=90,f5=130
	 time5++;
	if(time5<200)
	{BELOW_ONE(u1);
	BELOW_TWO(u2);
	BELOW_THREE(u3);
	 BELOW_FOUR(u4);
	BELOW_FIVE(u5);}

	//
	if(time5>=200)
	{
		if(u1<240){u1++;}
		BELOW_ONE(u1);
		BELOW_TWO(90);
		BELOW_THREE(150);
		BELOW_FOUR(90);
		BELOW_FIVE(150);}
}
//float FOUR1=0;
int n5=0;
void DUOJI_LOCATION_INIT_SPORT(float FOUR)
{//f1=135,f2=180,f3=180,f4=50,f5=175
	
	//n5++;
	BELOW_ONE(135);
	BELOW_TWO(180);
	//BELOW_THREE(180);
	BELOW_THREE(180);
//4不可以超出150，会撞
	//40是正向水平
	
	// BELOW_FOUR(40-FOUR);
	//40往上是后仰
	
	 //BELOW_FOUR(50-FOUR);

	FOUR1=50+(FOUR)/2;
	BELOW_FOUR(FOUR1);
	FOUR1=0;
	BELOW_FIVE(175);
	//这个需要测试
	//f1=135,f2=180,f3=180,f4=50,f5=175
}	
