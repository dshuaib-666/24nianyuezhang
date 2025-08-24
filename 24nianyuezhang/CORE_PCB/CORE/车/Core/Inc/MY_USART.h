#ifndef _MY_USART_H
#define _MY_USART_H

#include "main.h"

#define RXBUFFER_LEN 33		//接收3类数据，一共33位
typedef struct
{
	float angle[3];
}Angle;

typedef struct
{
	float a[3];
}Acc;

typedef struct
{
	float w[3];
}SGyro;


typedef struct//四元数
{ float q[4];
}SQ;

typedef struct//磁场输出
{
	float h[3];
}SMag;

typedef struct//气压高度
{
	float lPressure;
	float lAltitude;
}SPress;

typedef struct//经纬度
{
	float lLon;
	float lLat;
}SLonLat;

typedef struct User_USART
{
		uint8_t Rx_flag;											
		uint8_t Rx_len;												
		uint8_t frame_head;					//帧头
		uint8_t RxBuffer[RXBUFFER_LEN];		//接收缓冲
		Angle angle;						//角度
		Acc acc;								//加速度
		SGyro w;								//角速度
		SMag h;									//磁场
		SPress lPressure;   	  //气压
		SPress lAltitude;     	//高度
		SLonLat lLon;						//经度
		SLonLat lLat;						//维度
		SQ q; 									//四元数
}User_USART;



void User_USART_Init(User_USART *Data);
#endif
