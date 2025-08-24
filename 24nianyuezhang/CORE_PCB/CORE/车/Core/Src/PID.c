#include "PID.h"


//typedef struct PID _PID;
typedef struct PID _PID;
typedef struct 
{
	float kp;        // 比例系数
	float ki;        // 积分系数
	float kd;        // 微分系数
}PID;

PID straightlin_PID=
{
	.kp=350,		//赋值比例值-80
	.ki=0,			//赋值积分值-10
	.kd=30,			//赋值微分值
};
PID Grayscal_PID=
{
	.kp=3000,		//赋值比例值-80
	.ki=0,			//赋值积分值-10
	.kd=0,			//赋值微分值
};

PID speed_PID=
{
	.kp=185.185185, //赋值比例值-80
	.ki=0,					//赋值积分值-10
	.kd=0,					//赋值微分值
};
int PositionPID(float deviation,PID pid)
{
	float Position_KP=pid.kp,Position_KI=pid.ki,Position_KD=pid.kd;
	static float Bias,Pwm,Integral_bias,Last_Bias;
	Bias=deviation;                         		         //计算偏差
	Integral_bias+=Bias;	                               //求出偏差的积分
	Pwm=Position_KP*Bias+Position_KI*Integral_bias+Position_KD*(Bias-Last_Bias); //位置式PID控制器
	Last_Bias=Bias;                                      //保存上一次偏差 
	return Pwm;    
}
// 调用PositionPID函数，传入对应PID实例
int position_pid_for_straight_line(float deviation) 
{
	return PositionPID(deviation, straightlin_PID);
}

int position_pid_for_grayscale(float deviation) 
{
  return PositionPID(deviation, Grayscal_PID);
}

int position_pid_for_SPEED(float deviation) 
{
  return PositionPID(deviation, speed_PID);
}

