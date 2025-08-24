/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "DUOJI.h"
#include "oled.h"
#include "LED.h"
#include "MY_USART.h"
#include "jy901.h"
#include "stdio.h"
#include "LASER.h"
#include "ENCODER.h"
#include "MOTOR.h"
#include "SPORT.h"
#include "PID_COUNTER.h"
#include "Raspberry Pi.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
extern User_USART JY901_data;
float MIDDLE;
extern uint8_t buf[10];
extern float pitch,roll,yaw;
extern float Encoder_Left_BEFORE;
extern float Encoder_Left_BEFORE,Encoder_Right_BEFORE,Encoder_Left_FRONT,Encoder_Right_FRONT;
extern int duoji;
extern float Encoder_Left_BEFORE_SUM,Encoder_Right_BEFORE_SUM,Encoder_Left_FRONT_SUM,Encoder_Right_FRONT_SUM;
float k,b,l,p;
uint8_t sb[10]="sadsad";
int o=0;
int t=1;
int speed=0;
float i1=0;
extern int st1;
extern int j1;
float o1=0,o2=0,o3=0;
extern int ras;
int time15=0;
uint8_t buffffff=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_TIM1_Init();
  MX_I2C2_Init();
  MX_USART2_UART_Init();
  MX_TIM13_Init();
  MX_TIM8_Init();
  MX_TIM9_Init();
  MX_TIM12_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  MX_USART1_UART_Init();
  MX_TIM7_Init();
  MX_TIM2_Init();
  MX_TIM10_Init();
  /* USER CODE BEGIN 2 */
  OLED_Init();
  OLED_Clear();
 //JY901_CONET();
	JY901_CONET();
  User_USART_Init(&JY901_data);
  HAL_TIM_Base_Start_IT(&htim7);
	DUOJI_PWM_Init();
	SPORT_PWM_Init();
	ENCODER_Init();
	LED_OFF();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  HAL_UART_Receive_IT(&huart1,&buffffff,2);
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	             TEST_13();
	  
	//  
	                 // HAL_UART_Transmit(&huart1,(uint8_t *)&buffffff,3 ,1);	
	 // LASER_ON();
		//HAL_Delay(2000);
                  	
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1){
		           if(buffffff==1){SPORT(0,0);}
		           if(buffffff==2){SPORT(3200,3200);}
		            if(buffffff==3){ CAR_LOCAT_LEFT(3200);
					}
				if(buffffff==4){CAR_LOCAT_RIGHT(3200);}
		             LED_TOGGLE();  
	                  HAL_UART_Receive_IT(&huart1,&buffffff, 1);
	
	}
}


//void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
//{
//	if(GPIO_Pin == GPIO_PIN_11)
//	{
//		
//	}
//	if(GPIO_Pin == GPIO_PIN_12)
//	{
//		
//	}
//	if(GPIO_Pin == GPIO_PIN_13)
//	{
//		
//	}
//	if(GPIO_Pin == GPIO_PIN_15)
//	{
//			ras = RASPBERRY();
//		  if(j1 == 1&&HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_15)==SET)
//			{
//				ras = RASPBERRY();
//				//HAL_GPIO_TogglePin(GPIOE,GPIO_PIN_5);
//			}
//			if(ras==4)
//			{	LASER_ON();
//				
//				j1=20;
//			}
//			if(ras==5)
//			{
//				duoji=5;
//				//LASER_ON();
//				j1 = 17;
//				
//				LASER_ON();
//				SPORT(0,0);
//			}
//			}
//	}

//5ms��ʱ���ж�
//���ڵ��ϲ�19��20�ı���
//5ms 
//3500 14
//3600 14.5
//3700 15
//3800 15.5
//3900 16
//4000 16.4  dui
//4100 17
//4200 17.5
//4300 17.9 dui
//4400 18.5                 `
//4500�ٶ�Ϊ19.1 ���
//4600�ٶ�Ϊ20.5 dui
//4700�ٶ�Ϊ21 dui
//4800�ٶ� 21.5
//5000 �ٶ�22.5
//5100 22.8
//5200 23.2
//5300 23.6
//5400 24
//5500 �ٶ�24.4dui
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim== (&htim7))
  {
	 // TEST_13();
	  //DUOJI_LEFT();
	//  SP();
	//  TEST_13();
	// PID_compound(5500);
	     //  TEST_13();
//  PID_compound(5000);	
	         //      DUOJI_LEFT();

//	  
//	  o1=Grayscal_distance_GET();
//	    		sprintf((char *)buf,"%f ",o1);  

//	HAL_UART_Transmit(&huart1,(uint8_t *)&buf,6 ,1);	 
  }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
