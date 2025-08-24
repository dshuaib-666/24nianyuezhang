#include "Grayscal_estimate.h"
//定义当前位置，头的歪度，比如中间8，9，10亮定义为0（期望值），
float distance;
int se = 1;
int se_fine=0;//检测细白线
int se_break=0;
 
//void Grayscal_TEST(int Grayscal)
//{
//	HAL_GPIO_ReadPin();
//}
//#define Grayscal_1 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_13)
//#define Grayscal_2 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_12)
//#define Grayscal_3 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_10)
//#define Grayscal_4 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_8)
//#define Grayscal_5 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_7)
//#define Grayscal_6 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1)
//#define Grayscal_7 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0)
//#define Grayscal_8 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_5)
//#define Grayscal_9 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_4)
//#define Grayscal_10 HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7)
//#define Grayscal_11 HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4)
//#define Grayscal_12 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_0)
//#define Grayscal_13 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_1)
//#define Grayscal_14 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_3)
//#define Grayscal_15 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_2)
//#define Grayscal_16 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_1)
//#define Grayscal_17 HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_0)
//#define Grayscal_18 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_2)
//#define Grayscal_19 HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_3)

  int gr0=0,gr1=0,gr2=0,gr3=0,gr4=0,gr5=0,gr6=0,gr7=0,gr8=0,gr9=0,gr10=0,gr11=0,gr12=0,gr13=0,gr14=0,gr15=0,gr16=0,gr17=0,gr18=0,gr19=0;
int grf1=0,grf2=0,grf3=0,grf4=0,grf5=0,grf6=0,grf7=0,grf8=0,grf9=0,grf10=0,grf11=0;
int grb=0;
int grw=0;

//只使用    Grayscal_1   Grayscal_5     Grayscal_6  Grayscal_9 Grayscal_10，   Grayscal_11， Grayscal_17     Grayscal_18      Grayscal_19
int Grayscal_distance_GET(void)
{
//小车往右偏，从0到-11，小车越往右偏
if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == BREAK &&Grayscal_10 == BREAK && Grayscal_11== BREAK&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{	distance = 0;
		se = 1;
		se_fine=0;
		se_break=0;
	}

 if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==BREAK&&Grayscal_9 == BREAK &&Grayscal_10 == BREAK && Grayscal_11== BREAK&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{	distance = -1;
		se = 1;
		se_fine=0;
		se_break=0;
	}

   if(Grayscal_1==OTHER&&Grayscal_5==BREAK&&Grayscal_6==BREAK&&Grayscal_9 == BREAK &&Grayscal_10 == BREAK && Grayscal_11== BREAK&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{	distance = -2;
		se = 1;
		se_fine=0;
		se_break=0;
	}       
	
	if(Grayscal_1==OTHER&&Grayscal_5==BREAK&&Grayscal_6==BREAK&&Grayscal_9 == BREAK &&Grayscal_10 == BREAK && Grayscal_11== OTHER&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{	distance = -2;
		se = 1;
		se_fine=0;
		se_break=0   ;
	}



if(Grayscal_1==OTHER&&Grayscal_5==BREAK&&Grayscal_6==BREAK&&Grayscal_9 == BREAK &&Grayscal_10 == OTHER && Grayscal_11== OTHER&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{	
		
		distance = -2;
		se = 1;
		se_fine=0;
		se_break=0;
	}


if(Grayscal_1==BREAK&&Grayscal_5==BREAK&&Grayscal_6==BREAK&&Grayscal_9 == BREAK &&Grayscal_10 == OTHER && Grayscal_11== OTHER&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{	            
		distance = -3;
		se = 1;
		se_fine=0;
		se_break=0;
	}


if(Grayscal_1==BREAK&&Grayscal_5==BREAK&&Grayscal_6==BREAK&&Grayscal_9 == OTHER &&Grayscal_10 == OTHER && Grayscal_11== OTHER&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{	
		distance = -4;
		se = 1;
		se_fine=0;
		se_break=0;}
	
       if(Grayscal_1==BREAK&&Grayscal_5==BREAK&&Grayscal_6==OTHER&&Grayscal_9 == OTHER &&Grayscal_10 == OTHER && Grayscal_11== OTHER&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{
		distance = -5;
		se = 1;
		se_fine=0;
		se_break=0;
	}
       if(Grayscal_1==BREAK&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == OTHER &&Grayscal_10 == OTHER && Grayscal_11== OTHER&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{	
		distance = -6;
		se = 1;
		se_fine=0;
		se_break=0;
	}
	
	//接下来是左偏，为正
	 if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == BREAK &&Grayscal_10 == BREAK && Grayscal_11== BREAK&& Grayscal_17 == BREAK&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{	
		distance = 1;
		se = 1;
		se_fine=0;
		se_break=0;
	}
	 if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == OTHER &&Grayscal_10 == BREAK && Grayscal_11== BREAK&& Grayscal_17 == BREAK&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{
		distance =2;
		se = 1;
		se_fine=0;
		se_break=0;
	}
	 if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == OTHER &&Grayscal_10 == OTHER && Grayscal_11== BREAK&& Grayscal_17 == BREAK&&Grayscal_18 == OTHER&&Grayscal_19 == OTHER)
	{	
		
	distance = 3;
		se = 1;
		se_fine=0;
		se_break=0;
	}
	 if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == OTHER &&Grayscal_10 == OTHER && Grayscal_11== BREAK&& Grayscal_17 == BREAK&&Grayscal_18 == BREAK&&Grayscal_19 == OTHER)
	{	
		
	distance = 3;
		se = 1;
		se_fine=0;
		se_break=0;
	}
	if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == OTHER &&Grayscal_10 == OTHER && Grayscal_11== BREAK&& Grayscal_17 == BREAK&&Grayscal_18 == BREAK&&Grayscal_19 == BREAK)
	{	
		
	distance = 4;
		se = 1;
		se_fine=0;
		se_break=0;
	}

	 if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == OTHER &&Grayscal_10 == OTHER && Grayscal_11== OTHER&& Grayscal_17 == BREAK&&Grayscal_18 == BREAK&&Grayscal_19 == OTHER)
	{	distance = 3;
		se = 1;
		se_fine=0;
		se_break=0;
	}
	
	 if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == OTHER &&Grayscal_10 == OTHER && Grayscal_11== OTHER&& Grayscal_17 == BREAK&&Grayscal_18 == BREAK&&Grayscal_19 == BREAK)
	{	
		distance =4;
		se = 1;
		se_fine=0;
		se_break=0;
	}
		 if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == OTHER &&Grayscal_10 == OTHER && Grayscal_11== OTHER&& Grayscal_17 == OTHER&&Grayscal_18 == BREAK&&Grayscal_19 == BREAK)
	{	distance = 5;
		se = 1;
		se_fine=0;
		se_break=0;
	}
		 if(Grayscal_1==OTHER&&Grayscal_5==OTHER&&Grayscal_6==OTHER&&Grayscal_9 == OTHER &&Grayscal_10 == OTHER && Grayscal_11== OTHER&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER&&Grayscal_19 == BREAK)
	{	distance = 6;
		se = 1;
		se_fine=0;
		se_break=0;
	}
	
					
//	               if( Grayscal_17 == BREAK&&Grayscal_18 == BREAK&&Grayscal_19 == BREAK    )   
//				   {
//									distance = 6;
//					se = 1;
//					se_fine=0;
//					se_break=0;
//				   }
	                if( Grayscal_17 == OTHER&&Grayscal_18 == BREAK&&Grayscal_19 == BREAK    )   
				   {
									distance = 7;
					se = 1;
					se_fine=0;
					se_break=0;
				   }
//	                      if(Grayscal_19 == BREAK  ){      
//									distance = 7;
//					se = 1;
//					se_fine=0;
//					se_break=0;
//						  
//						  }
				   
	//接下来是判定黑白线段
	if(Grayscal_1 == BREAK&& Grayscal_5 == BREAK && Grayscal_6 == BREAK &&Grayscal_9 == BREAK&& Grayscal_10 == BREAK && Grayscal_11== BREAK&& Grayscal_17 == BREAK&&Grayscal_18 == BREAK && Grayscal_19 == BREAK)
	{
	
			
			se = 2;
		se_fine=0;
		se_break=1;
	}

	 if(Grayscal_1 == OTHER&& Grayscal_5 == OTHER && Grayscal_6 == OTHER &&Grayscal_9 == OTHER&& Grayscal_10 == OTHER && Grayscal_11== OTHER&& Grayscal_17 == OTHER&&Grayscal_18 == OTHER && Grayscal_19 == OTHER)
	{
	
			
			
			se = 3;
		se_fine=1;

	}
            return    distance;
}
