#include "PID_COUNTER.h"
#include "MOTOR.h"
float pitch,roll,yaw;
uint8_t buf[10];
extern int se;
extern float Encoder_Left_BEFORE,Encoder_Right_BEFORE,Encoder_Left_FRONT,Encoder_Right_FRONT;
void PID_COUNTER_STR(void)
{
	JY901_GET(&pitch,&roll,&yaw);
	sprintf((char *)buf,"%f    ",yaw);
	OLED_ShowString(0,0,buf,16);
}
extern float distance_1;//从灰度识别得到的当前值
//定义每个轮子目标值，在灰度上Grayscal_LEFT_FNORT,Grayscal_LEFT_BELOW相等（同边，但在速度环不一样，速度环对每个轮子单独控制）
float Grayscal_LEFT_FNORT,Grayscal_LEFT_FNORT,Grayscal_LEFT_FNORT,Grayscal_LEFT_FNORT;
//定义一个接受distance值
float distance_1;
//定义每个轮子期望值
float Grayscal_amend;
float Grayscal_LEFT_FNORT_expect,Grayscal_LEFT_BELOW_expect,Grayscal_RIGHT_FNORT_expect,Grayscal_RIGHT_BELOW_expect;
void Grayscal_PID_counter(int MOTOR1,int MOTOR2,float *Grayscal_amend)
{
//distance_1是0-distanc，所以不需要额外参数，distance以0为原点
	distance_1=Grayscal_distance_GET();
	*Grayscal_amend=position_pid_for_grayscale(distance_1);
//是加是减要根据情况测试一下就知道
//得到期望值，再传给速度环作为输入值
//	*Grayscal_LEFT_FNORT_expect=MOTOR1+Grayscal_amend;
//	*Grayscal_LEFT_BELOW_expect=*Grayscal_LEFT_FNORT_expect;
//	*Grayscal_RIGHT_FNORT_expect=-MOTOR2-Grayscal_amend;
//	*Grayscal_RIGHT_BELOW_expect=*Grayscal_RIGHT_FNORT_expect;
}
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
//4400 18.5
//4500速度为19.1 零点
//4600速度为20.5 dui
//4700速度为21 dui
//4800速度 21.5
//5000 速度22.5
//5100 22.8
//5200 23.2
//5300  23.6
//5400  24
//5500 速度24.4dui 
//定义一个数组用于对应相应的值
//float speed_s[20]={14,14.5,15,15.5,16,16.4,17, 17.5,17.9,18.5,19.1,20.5,21,21.5,22.5,22.8,23.2,23.6,24,24.4};
////定义数组序号r
//int r1,r2,r3,r4;
//定义期望值
float  speed_expect;
//速度环
//观测值由四个编码器
//定义每个轮子的改变量
//4500时的脉冲数为587（下地）作为目标值
float Encoder_Left_BEFORE_amend,Encoder_Left_FRONT_amend,Encoder_RIGHT_BEFORE_amend,Encoder_RIGHT_FRONT_amend;
//定义偏差值，是期望值（）-当前值
float Encoder_Left_BEFORE_deviation,Encoder_Left_FRONT_deviation,Encoder_RIGHT_BEFORE_deviation,Encoder_RIGHT_FRONT_deviation;
void SPEED_PID(float *Encoder_Left_BEFORE_amend,float *Encoder_Left_FRONT_amend,float *Encoder_RIGHT_BEFORE_amend,float *Encoder_RIGHT_FRONT_amend,float MOTOR)
{	
	
	Grayscal_PID_counter(MOTOR,MOTOR,&Grayscal_amend);
//单边前后轮一样，得到每个轮子期望目标值
	Grayscal_LEFT_FNORT_expect=MOTOR+Grayscal_amend;
	Grayscal_LEFT_BELOW_expect=Grayscal_LEFT_FNORT_expect;
	Grayscal_RIGHT_FNORT_expect=MOTOR-Grayscal_amend;
	Grayscal_RIGHT_BELOW_expect=Grayscal_RIGHT_FNORT_expect;
//限额
		if(Grayscal_LEFT_FNORT_expect>=12000){Grayscal_LEFT_FNORT_expect=12000;}
		if(Grayscal_LEFT_FNORT_expect<=-5000){Grayscal_LEFT_FNORT_expect=-5000;}
		if(Grayscal_LEFT_BELOW_expect>=12000){Grayscal_LEFT_BELOW_expect=12000;}
		if(Grayscal_LEFT_BELOW_expect<=-5000){Grayscal_LEFT_BELOW_expect=-5000;}
		if(Grayscal_RIGHT_FNORT_expect>=12000){Grayscal_RIGHT_FNORT_expect=12000;}
		if(Grayscal_RIGHT_FNORT_expect<=-5000){Grayscal_RIGHT_FNORT_expect=-5000;}
		if(Grayscal_RIGHT_BELOW_expect>=12000){Grayscal_RIGHT_BELOW_expect=12000;}
		if(Grayscal_RIGHT_BELOW_expect<=-5000){Grayscal_RIGHT_BELOW_expect=-5000;}
//		由matlab 得到每一个期望值（速度环）=灰度pid改变后的速度值*0.0054-5.0614（数据来自手测）
		speed_expect=Grayscal_LEFT_FNORT_expect*0.0054-5.0614;//不使用的量，用于理解
	
	
	
//	//求序号值进行一一对应
//	r1=(Grayscal_LEFT_FNORT_expect-3500)/100;
//	r2=(Grayscal_LEFT_BELOW_expect-3500)/100;
//	r3=(Grayscal_RIGHT_FNORT_expect-3500)/100;
//	r4=(Grayscal_RIGHT_BELOW_expect-3500)/100;
	
	//得到期望值，与实际值相减得到误差值deviation
	READ_1(&Encoder_Left_BEFORE,&Encoder_Right_BEFORE,&Encoder_Left_FRONT,&Encoder_Right_FRONT);
	Encoder_Left_FRONT_deviation=(Grayscal_LEFT_FNORT_expect*0.0054-5.0614)-Encoder_Left_FRONT;
	Encoder_Left_BEFORE_deviation=(Grayscal_LEFT_BELOW_expect*0.0054-5.0614)-Encoder_Left_BEFORE;
	Encoder_RIGHT_FRONT_deviation=(Grayscal_RIGHT_FNORT_expect*0.0054-5.0614)-Encoder_Right_FRONT;
	Encoder_RIGHT_BEFORE_deviation=(Grayscal_RIGHT_BELOW_expect*0.0054-5.0614)-Encoder_Right_BEFORE;
	
//代入pid速度环
//得到每个轮子的需要改变值
//数量级为个位数，范围为-5，0，5
		*Encoder_Left_FRONT_amend=position_pid_for_SPEED(Encoder_Left_FRONT_deviation);
		*Encoder_Left_BEFORE_amend=position_pid_for_SPEED(Encoder_Left_BEFORE_deviation);
		*Encoder_RIGHT_FRONT_amend=position_pid_for_SPEED(Encoder_RIGHT_FRONT_deviation);
		*Encoder_RIGHT_BEFORE_amend=position_pid_for_SPEED(Encoder_RIGHT_BEFORE_deviation);
	
		
		
	
		
		
	
}
//灰度循迹pid
//
//两个pid合计
// Encoder_Left_BEFORE,Encoder_Right_BEFORE,Encoder_Left_FRONT,Encoder_Right_FRONT;
//四个轮子接下来经过改变后的值

void PID_compound(int MOTO)
{
	float MOTOR_Left_BEFORE,MOTOR_Right_BEFORE,MOTOR_Left_FRONT,MOTOR_Right_FRONT;
//灰度pid得到期望值Grayscal_LEFT_FNORT_expect
//Grayscal_PID_counter(4500,4500);
//速度环pid将期望值期望值Grayscal_LEFT_FNORT_expect作为目标值
	SPEED_PID(&Encoder_Left_BEFORE_amend,&Encoder_Left_FRONT_amend,&Encoder_RIGHT_BEFORE_amend,&Encoder_RIGHT_FRONT_amend,MOTO);//得到每个轮子的改变值
	MOTOR_Left_FRONT = Grayscal_LEFT_FNORT_expect + Encoder_Left_FRONT_amend;
	MOTOR_Right_FRONT = Grayscal_RIGHT_FNORT_expect + Encoder_RIGHT_FRONT_amend;
	MOTOR_Left_BEFORE = Grayscal_LEFT_BELOW_expect + Encoder_Left_BEFORE_amend;
	MOTOR_Right_BEFORE = Grayscal_RIGHT_BELOW_expect + Encoder_RIGHT_BEFORE_amend;//限额
	
	if(MOTOR_Left_FRONT>=15000){MOTOR_Left_FRONT=15000;}
	if(MOTOR_Left_FRONT<=-10000){MOTOR_Left_FRONT=-10000;}
	if(MOTOR_Right_FRONT>=15000){MOTOR_Right_FRONT=15000;}
	if(MOTOR_Right_FRONT<=-10000){MOTOR_Right_FRONT=-10000;}
	if(MOTOR_Left_BEFORE>=15000){MOTOR_Left_BEFORE=15000;}
	if(MOTOR_Left_BEFORE<=-10000){MOTOR_Left_BEFORE=-10000;}
	if(MOTOR_Right_BEFORE>=15000){MOTOR_Right_BEFORE=15000;}
	if(MOTOR_Right_BEFORE<=-10000){MOTOR_Right_BEFORE=-10000;}

//  全黑停下
//	MOTOR_Left_FRONT=se*MOTOR_Left_FRONT;
//	MOTOR_Right_FRONT=se*MOTOR_Right_FRONT;
//	MOTOR_Left_BEFORE=se*MOTOR_Left_BEFORE;
//	MOTOR_Right_BEFORE=se*MOTOR_Right_BEFORE;

	//目标值经过修改后传进去
	MOTOR_LEFT_FRONT(MOTOR_Left_FRONT);
	MOTOR_RIGHT_FRONT(MOTOR_Right_FRONT);
	MOTOR_LEFT_BELOW(MOTOR_Left_BEFORE);
	MOTOR_RIGHT_BELOW(MOTOR_Right_BEFORE);

}
//只有灰度传感器的pid，没有速度环
void PID_compound_Grayscal(int motor)
{
	float am;
	float g_l_f,g_l_b,g_r_f,g_r_b;
	Grayscal_PID_counter(motor,motor,&am);
	//sprintf((char *)buf,"%f      ",am);
	//OLED_ShowString(0,0,buf,16);
	g_l_f=(motor+am);
	g_l_b=g_l_f;
	g_r_f=(motor-am);
	g_r_b=g_r_f;
	
	if(g_l_f>=8000){g_l_f=8000;}
	if(g_l_f<=-6000){g_l_f=-6000;}
	if(g_l_b>=8000){g_l_b=8000;}
	if(g_l_b<=-6000){g_l_b=-6000;}
	if(g_r_f>=8000){g_r_f=8000;}
	if(g_r_f<=-6000){g_r_f=-6000;}
	if(g_r_b>=8000){g_r_b=8000;}
	if(g_r_b<=-6000){g_r_b=-6000;}
	
	
		
	MOTOR_LEFT_FRONT(g_l_f);
	MOTOR_RIGHT_FRONT(g_r_f);
	MOTOR_LEFT_BELOW(g_l_b);
	MOTOR_RIGHT_BELOW(g_r_b);
}

void PID_SP(float  MOTOR)//纯速度环
{
	//float *Encoder_Left_BEFORE,float *Encoder_Right_BEFORE,float *Encoder_Left_FRONT,float *Encoder_Right_FRONT
	float lb_expect,rb_expect,lf_expect,rf_expect;//定义期望值
	float lb,rb,lf,rf;//定义观测值
	float lb_am,rb_am,lf_am,rf_am;//定义偏差值
	float lb_PID,rb_PID,lf_PID,rf_PID;//定义轮子接下来的额外改变值
	float lb_PWM,rb_PWM,lf_PWM,rf_PWM;//定义轮子接下来的改变值
	READ_1(&lb,&rb,&lf,&rf);//得到观测值
	//Grayscal_LEFT_FNORT_expect*0.0054-5.0614是轮子转速转化到速度环上的比例函数
	lb_expect=MOTOR*0.0054-5.0614;
	rb_expect=MOTOR*0.0054-5.0614;
	lf_expect=MOTOR*0.0054-5.0614;
	rf_expect=MOTOR*0.0054-5.0614;
	//得到误差值
	lb_am=lb_expect-lb;
	rb_am=rb_expect-rb;
	lf_am=lf_expect-lf;
	rf_am=rf_expect-rf;
	
	//传入PID里得到每个轮子需要额外改变的值
	lb_PID=position_pid_for_SPEED(lb_am);
	rb_PID=position_pid_for_SPEED(rb_am);
	lf_PID=position_pid_for_SPEED(lf_am);
	rf_PID=position_pid_for_SPEED(rf_am);
	
	//得到接下来要改变的值
	lb_PWM=lb_expect+lb_PID;
	rb_PWM=rb_expect+rb_PID;
	lf_PWM=lf_expect+lf_PID;
	rf_PWM=rf_expect+rf_PID;
	
	//必要的操作，限幅
	if(lb_PWM>10000){lb_PWM=10000;}
	if(lb_PWM<5000){lb_PWM=5000;}
	if(rb_PWM>10000){rb_PWM=10000;}
	if(rb_PWM<5000){rb_PWM=5000;}
	if(lf_PWM>10000){lf_PWM=10000;}
	if(lf_PWM<5000){lf_PWM=5000;}
	if(rf_PWM>10000){rf_PWM=10000;}
	if(rf_PWM<5000){rf_PWM=5000;}
	//将得到的每个轮子接下来改变量经过等比例放大后放入轮子里
	MOTOR_LEFT_FRONT(lf_PWM);
	MOTOR_RIGHT_FRONT(rf_PWM);
	MOTOR_LEFT_BELOW(lb_PWM);
	MOTOR_RIGHT_BELOW(rb_PWM);
}
