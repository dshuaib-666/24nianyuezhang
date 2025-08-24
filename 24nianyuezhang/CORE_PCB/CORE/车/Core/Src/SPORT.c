#include "SPORT.h"
#include "MOTOR.h"
#include "PID_COUNTER.h"
#include "stdio.h"
#include "usart.h"
#include "gpio.h"
#include "string.h"
#include "duoji.h"
#include "LASER.h"
#include "gpio.h"

extern int se;
extern int se_break;
float i2 = 0,i3 = 0,i4 = 0,i5;
uint8_t bnffff[20];
char A[]={0XA};
uint8_t a1 = 0;
uint8_t a2 = 0;
uint8_t a3 = 0;
uint8_t z1 = 0,z2 = 0,z3 = 0,z4 = 0,z5 = 0,z6 = 0;//z用于置零用,z6用于俯仰角置零
uint8_t n = 0;//几次（用作于停止计算时间）
uint8_t k1 = 0,k2 = 0,k3 = 0,k4 = 0;//k用于跑出宽线
uint8_t j1 = 31;//j1用于表示现在的进度在哪个环节

uint8_t duoji = 1;//舵机状态判定，1为默认状态，2为右抓，3为左抓
extern int se_fine;
float pit = 0,rol,ya;
float main_sport(void);//舵机运动
int n3 = 0;
int n4 = 0;
int time10=0;
void shooting_target(void)//射击标靶
{
	
}
int ras = 0;
void dump_item(void)//倾倒物品
{
	

//	sprintf((char *)bnffff,"%d  ",ras);
//	HAL_UART_Transmit(&huart1,(uint8_t *)&bnffff,2 ,1);	
//	
	//OLED_ShowNum(0,0,ras,2,16);
}
 
int jy2 = 0;

void detection_QRcodes(void)//扫二维码
{
	if(jy2 == 0)
	{
		SPORT(0,0);
		jy901_4ms();
	}
//	if(n<200&&k1==0&&jy2==1)
//	{n++;
//	SPORT(0,0);}
//	if(n==200&&k1==0&&jy2==1)//到时间就开始启动
//	{
//		k1=1;
//	}
	if(jy2 == 1)
	{
//ras=RASPBERRY();
		if(ras == 1 || ras == 2 || ras == 3)
		{
			Grayscal_distance_GET();
			SPORT(2500,2500);
			X1_AND_X2(&i2,&i3);
			if(i2 > 5)//黑线宽3.8cm，开始循迹进到下一个
			{
				j1 = 2;//跑出宽黑线进入下一个循迹
			}
		}
		else
		{
			ras = RASPBERRY();
			SPORT(0,0);
		}
	}
}
int time1 = 0;

void clip_item(void)//夹物品
{
	//ras从1-9是第一个位置停车
	//10-18是第二个位置
	//19-27是第三个位置
	//ras=2;
	
	if(i2 < 6 && k2 == 0 && ras == 1)//k2是夹物品的三个任务
	{
		X1_AND_X2(&i2,&i3);//刚进来时i2被置零，为0
		SPORT(2500,2500);
	}
	if(i2 >= 6 && i2 < 19.7 && k2 == 0 && ras == 1)//k2是夹物品的三个任务
	{
		X1_AND_X2(&i2,&i3);//刚进来时i2被置零，为0
		PID_compound_Grayscal(2500);
	}
	if(i2 >= 19.7 && k2 == 0 && ras == 1)//在大概这个地方停下来
	{
		SPORT(0, 0);
		j1 = 11;
		duoji = 2;
		k2 = 1;
//		if(n==200)
//		{
//		k2=1;//进入下一个
//		j1=4;
//		}
		
	
	}
	
	if(i2 < 5 && k2 == 0 && ras == 2)//k2是夹物品的三个任务
	{
		//n=0;
		//SPORT(2500,2500);
//		SPORT(2500, 2500);	
//		X1_AND_X2(&i2,&i3);//刚进来时i2被置零，为0
		X1_AND_X2(&i2,&i3);//刚进来时i2被置零，为0
		SPORT(2500,2500);
		
	}
	if(i2 >= 5 && i2 < 34.7 && k2 == 0 && ras == 2)//k2是夹物品的三个任务
	{
		X1_AND_X2(&i2,&i3);//刚进来时i2被置零，为0
		//n=0;
		PID_compound_Grayscal(2500);
	}
	
	if(i2 >= 34.7 && k2 == 0 && ras == 2)//在大概这个地方停下来
	{
		//n++;//模拟在这里停下干活
		SPORT(0, 0);
		duoji = 2;
		j1 = 11;
		k2 = 1;
//		if(n==200)
//		{
//		k2=1;//进入下一个
//		j1=4;
//		}
		
	
	}
	
	if(i2 < 5 && k2 == 0 && ras == 3)//先开出白线区域，在进行循迹
	{
		X1_AND_X2(&i2,&i3);
		SPORT(2500,2500);
	}
	if(i2 >= 5 && i2 < 49.7 && k2 == 0 && ras == 3)//k2是夹物品的三个任务
	{
		X1_AND_X2(&i2,&i3);
		PID_compound_Grayscal(2500);
	}
	if(i2 >= 49.7 && k2==0&&ras==3)//在大概这个地方停下来
	{
		//n++;//模拟在这里停下干活
		SPORT(0, 0);
		duoji=2;
		j1=11;
		
		k2=1;
//		if(n==200)
//		{
//		k2=1;//进入下一个
//		j1=4;
//		}
		
	
	}
	
}

void SPORT_PWM_Init(void)
{
	PWM_Init();
}
void SPORT_JY(void)
{
	
	//i2=Grayscal_distance_GET();
	if(jy2 == 0)
	{
		jy901_4ms();
	}
	if(jy2 == 1)
	{
		JY901_GET(&i2,&i3,&i4);
		sprintf((char *)bnffff,"%f  ",i4);
		HAL_UART_Transmit(&huart1,(uint8_t *)&bnffff,6 ,3);
	}
//	X1_AND_X2(&i2,&i3);
//	sprintf((char *)bnffff,"%f ",i3);
//	HAL_UART_Transmit(&huart1,(uint8_t *)&bnffff,6 ,1);		
}

void SPORT(int MOTOR1,int MOTOR2)
{
	MOTOR_COUNTER_RIGHT(MOTOR2);
	MOTOR_COUNTER_LEFT(MOTOR1);
}

float pit1 = 0;
int time2 = 0;
int time6 = 0;
int time8 = 0;
int time7 = 0;
float pi1=0,ro1=0,ya1=0;
int time9=0;
int time11=0;
void SP(void)
{
//	duoji=3;
//	
//	j1=20;
	pit1 = main_sport();
//	if(j1 == 30)//停40s
//	{	
//		time7++;
//		if(time7 >= 8000)
//		{
//			j1 = 31;
//		}
//	}
	if(j1 == 31)
	{	
		time8++;
		SPORT(3000,3000);
		if(time8 > 600)
		{
			j1 = 0;
		}
	}
	if(se == 1 && j1 == 0)//开始循迹,第一个寻线的任务为j1为0；
	{
		i2 = 0;
		PID_compound(5000);	
	}
	
	if(se == 2 && j1 == 0)//到位置
	{	
		//SPORT();
		j1 = 1;
	}
	
	if(j1 == 1)//扫二维码,到了地方
	{		
		if(z1 == 0)
		{
			X1_AND_X2_ZERO(&i2,&i3);	
			z1 = 1;
		}//每一次到达宽线就进行定位置零，避免误差累计
		detection_QRcodes();
	}//扫二维码，达到i2 >= 15 && i2 <= 17时a1 = 1
	
	if(j1 == 2)//继续开始循迹，走到下一个任务点,离开第一个黑线，j1为2，进入下一段循迹
	{
		PID_compound(5000);
		X1_AND_X2(&i2,&i3);
	}
	if(se == 3 && j1 == 2)
	{
		j1 = 3;
		z2 = 0;
	}
//se=3为白线
	if(j1 == 3)//夹物品
	{
		if(z2 == 0)
		{	
			z2 = 1;
			//X1_AND_X2_ZERO(&i2,&i3);
			i2 = 0;
			i3 = 0;
		}//每一次到达宽线就进行定位置零，避免误差累计
	clip_item();//夹物品
	}
	if(j1 == 4)
	{
		PID_compound(3000);
		X1_AND_X2(&i2,&i3);
	}
	//到第二条白线，直接过就好
	if(j1 == 4 && se == 3)
	{
		j1 = 5;
	}
	
	if(j1 == 5 && k3 == 0)
	{
		if(z3 == 0 && k3 == 0)
		{
			X1_AND_X2_ZERO(&i2,&i3);
			z3 = 1;	
		}
		
		if(i2 < 6 && k3 == 0)//开出没用的白线
		{
			SPORT(3500,3500);
			X1_AND_X2(&i2,&i3);
		}
	
		if(i2 > 6 && k3 == 0)
		{
			j1 = 6;
			k3 = 1;
		}
	}
	if(j1 == 6)//开出白线，进入j1=6的巡线
	{
		PID_compound(4000);
//		PID_compound_Grayscal(6500);
		X1_AND_X2(&i2,&i3);
		
	}
	if(j1 == 6 && se == 2)//要是没有测到中间两条白线，那就直接进入下一个环节
	{
		//pit,rol,ya;
		JY901_GET(&pit,&rol,&ya);
		if(ya > 150 || ya < -150)
		{
			j1 = 9;
		}
	
	}
	if(j1 == 6 && se_fine == 1)//来到弯道的第一个细白线
	{
		j1 = 7;
	}
	if(j1 == 7)//要开出这条白线
	{
		if(z4 == 0)
		{
			

		

			X1_AND_X2_ZERO(&i2,&i3);
			z4 = 1;
		}
		if(i2 < 4)
		{	
			SPORT(4000,4000);
			X1_AND_X2(&i2,&i3);
		}
			if(i2 > 4)
			{
				j1 = 8;
			}
		}
if(j1 == 8)//进入弯道
		{
			
		PID_compound(4500);

//			PID_compound_Grayscal(6500);
			//X1_AND_X2(&i2,&i3);
			if(ya > 150 || ya < -150)
			{
				j1 = 9;
			}//后加的
	}
	
//	if(j1 == 8)//可能会检测不到j1=9的第二个白线
//	{
//		pit1 = main_sport();//更新pit1
//		
//		if(ya > 150 || ya < -150)
//		{
//			if(pit1 > 0.5)//具体测量，检测到上坡了
//			{
//				j1 = 10;
//			}
//		}
//	}
	if(j1 == 9)//出弯道白线之后开始循迹
	{	
		PID_compound(4500);
	}
	if(j1==9&&se==2)
	{j1=10;}
//	if(j1 == 8)//可能会检测不到j1=9的第二个白线
//	{
//		pit1 = main_sport();//更新pit1
//		
//		if(ya > 150 || ya < -150)
//		{
//			if(pit1 > 0.5)//具体测量，检测到上坡了
//			{
//				j1 = 10;
//			}
//		}
//	}
//	if(j1==8&&se_fine==1)//弯道出处第二个白线
//	{
//		if(z5==0)
//		{X1_AND_X2_ZERO(&i2,&i3);
//		z5=1;
//		}
//		if(i2<4)
//		{	SPORT(4000,4000);
//		X1_AND_X2(&i2,&i3);}
//		if(i2>4)
//		{
//			i4=0;
//			j1=9;
//		}}
//	if(j1 == 9)//出弯道白线之后开始循迹
//	{
////		PID_compound_Grayscal(6500);
//		
//		PID_compound(5000);
//		
//		//SPORT(0,0);
////		PID_compound();
////		//X1_AND_X2(&i2,&i3);
//		//X1_AND_X2_ENCODER(&i4);
//		
//		//JY901_GET(&pit,&rol,&ya);
//	}
	
	
	if(se == 2 && j1 == 9)
	{
		j1 = 10;
	}
	
	
//	if(j1 == 9 && pit1 > 0.5)	//来到坡道下面的位置
//	{
//		j1 = 10;
//	}
	
//	if(j1==10)//上坡了
//	{
//		
//		SPORT(5000,5000);
//		//X1_AND_X2(&i2,&i3);
//	}
	if(j1 == 10)//上坡了
	{	
		int s3,s4;	
		n4++;
//		if(n4<400)
//		{SPORT(6500,6500);
//		Grayscal_distance_GET();
//		}if(n4>=400)
//		{
//			SPORT(2600,2600);
//			Grayscal_distance_GET();
//		}
		s3 = 8000 - n4 * 4;
		//  s4=7500-n4*10;
		if(pit1>=-1)
		{if(s3 < 3500)
		{
			s3 = 3500;
		}
		SPORT(s3,s3);
		
		Grayscal_distance_GET();
		pit1 = main_sport();}
		
		if(pit1 < -1)
		{
			SPORT(2200,2200);
			Grayscal_distance_GET();
		}
	}
	
//	PID_SP(8500);

//		Grayscal_distance_GET();
//X1_AND_X2(&i2,&i3);
	
//	if(j1 == 10 && se == 1 && pit < 2)
//	{
//		j1=12;
//	//SPORT(0,0);
//	}
	//j111是右边夹子
	
	if(j1 == 10 && se == 1)
	{ 
		//n3++;
		//PID_compound(4000);
		j1=13;
		
		

//		if(n3 >= 5)
//		{
//			j1 = 13;
//		}
	}
	if(j1 == 13)          //下坡后不断循迹
	{ 
		//time9++;
		//Grayscal_distance_GET();
		 //PID_compound(4500);
				PID_compound_Grayscal(4000);
		JY901_GET(&pi1,&ro1,&ya1);
		duoji=4;
			if(ya1 < 6 && ya1 > -8)
			{
				HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_SET);
				   j1=19;
				
			}
			
			
			
	}
               if(j1==19)   //出弯到给一个慢速的循迹
			   {
			               PID_compound(1100);
			   }
	if(j1 == 14)//激光笔之后
	{
		//SPORT(0,0);//现在再测哪里漂，扫码后不知道j1是不是为14，进行停下目测
		PID_compound(3500);//没问题就把这个取消注释继续循迹
		//ras = RASPBERRY();
//		if(ras==5)
//		{
//		duoji=5;
//		j1=16;
//		}
		//SPORT(0,0);
		//float pi1=0,ro1=0,ya1=0;
		//JY901_GET(&pi1,&ro1,&ya1);
//			sprintf((char *)bnffff,"%f ",ya1);
//	HAL_UART_Transmit(&huart1,(uint8_t *)&bnffff,6 ,1);	
	}
	
	if(j1 == 14 && se == 2)
	{
		j1 = 15;
		//duojj1 = 15;i=5
//		time1++;
//		SPORT(0,0);
//		if(time1 < 400)
//		{
//			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET);
//			SPORT(2500,2500);
//		}
//		if(time1 > 400)
//		{
//			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET);
//			j1 = 15;
//		}
//			SPORT(0,0);
//		JY901_GET(&pi1,&ro1,&ya1);
//			sprintf((char *)bnffff,"%f ",ya1);
//	HAL_UART_Transmit(&huart1,(uint8_t *)&bnffff,6 ,1);	
//		if(ya1<3&&ya1<-4)
//		{	
//					
//				
//		}
		
	}
	//ras = RASPBERRY();
	if(j1 == 15)//走出黑线
	{		time11++;
		//SPORT(0,0);
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET);
		if(time11<200)
		{
			SPORT(2500,2500);}
			

		if(time11>=200)
		{
					j1=16;
		}
		
	}
//	if(ras==5)
//	{
//		SPORT(0,0);
//		duoji=5;
//	}
	
	
	if(j1 == 16)//进入下一段循迹
	{
		//PID_compound(3500);
//		ras = RASPBERRY();
//		if(ras!=5)
//		{PID_compound(3500);}
//		
//		if(ras==5&&k4==0)
//	{
//		duoji=5;
//		j1=17;
//	}
		PID_compound(1800);
}
	if(j1==16&&se==2)
	{
		SPORT(1200,1200);
	}
	if(j1==17)
	{
		duoji=5;
	SPORT(0,0);
	}
	if(j1==18)
	{PID_compound(3500);
	}
		
//	if(j1 == 16 && se == 2)
//	{
//		time2++;
//		if(time2 < 1000)
//		{
//			SPORT(0,0);
//		}
//		if(time2 >= 1000)
//		{
//			SPORT(3000,3000);
//		}
//		if(time2 > 1600)
//		{
//			j1 = 17;
//		}
//	}
	
//	if(j1 == 17)
//	{
//		PID_compound(4500);
//	}
//	
	if(j1 == 20)
	{
		LASER_ON();
		SPORT(0,0);
		time6++;
		if(time6 > 600)
		{
			j1=14;
			LASER_OFF();
//			JY901_GET(&pi1,&ro1,&ya1);

			//j1 = 14;
		}
	}
	if(j1==21)
	{
		duoji=5;
		SPORT(0,0);
		
	}
	if(j1==22)
	{
	SPORT(0,0);
	}
//	if(j1 == 21)//是到了黑线都没有检测到靶子信号
//	{	
//		ras = RASPBERRY();//进行轮询
//		if(ras!=4){SPORT(2500,2500);}//检测有无信号
//		if(ras==4)
//		{	time10++;
//			LASER_ON();//发射激光
//			if(time10>400){}
//		}
//		
//		
//	}
	
	
}
	
	
//	if(a3 == 1)//继续跑去下一个任务点
//	{
//		PID_compound();
//	}
//	
//	
//	
//	
//	
//	if(se == 2 && a3 == 1)//上坡。我有时间看看能不能写pid
//	{
//		SPORT(5000,5000);
//	}
	
float pit_read = 0;
float pit_am = 0;//定义俯仰角偏置
float main_sport(void)//舵机运动
{//float  pit,rol,ya;
		
	JY901_GET(&pit_read,&rol,&ya);
	pit=pit_read-pit_am;
		//之后的每一次都进行减掉这个偏差值，也就变成了0开始的
	if(duoji == 3)
	{	
		
		if(z6 == 0)
		{ 
			pit_am = pit_read;
			z6 = 1;
		}	
		pit = pit_read-pit_am;
	
		DUOJI_LOCATION_INIT(pit);
	}
	if(duoji == 2)//准备右边夹子
	{
		DUOJI_RIGHT();
	}
	if(duoji==1)
	{
		camera_right();
	}
	if(duoji==4)
	{
		camera_left();
	
	}
	
	if(duoji == 5)
	{
		DUOJI_LEFT();
	}
	if(duoji==6)
	{
//camera_Lght();
	}
	
	
	return pit;
}	
	
float test_X=0,text_Y=0;
float test_time=0;
void TEST_13(void)
{   
		DUOJI_LOCATION_TEST();	
		test_time++;
//		if(test_time<400)	
//		{SPORT(2800,2800);}
//		if(test_time>=400)
//		{SPORT(0,0);}
            X1_AND_X2(&test_X,&text_Y);
       	//	sprintf((char *)bnffff,"%f ",test_X);
		//一秒钟发三位数
//	if(test_time>100)
//	{HAL_UART_Transmit(&huart1,(uint8_t *)&bnffff,3 ,1);
//test_time=0;}		


}
	
	



	
	
	

	
	
	

































