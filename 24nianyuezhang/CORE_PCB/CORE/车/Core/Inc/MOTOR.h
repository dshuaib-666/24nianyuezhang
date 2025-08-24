#ifndef __MOTOR_H
#define __MOTOR_H


void PWM_Init(void);

void MOTOR_COUNTER_RIGHT(int speed);
void MOTOR_COUNTER_LEFT(int speed);

void MOTOR_LEFT_FRONT(int speed);

void MOTOR_RIGHT_FRONT(int speed);

void MOTOR_LEFT_BELOW(int speed);
void MOTOR_RIGHT_BELOW(int speed);
void MOTOR_COUNTER_FRONT(int speed);

     void CAR_LOCAT_LEFT(int motor);
   void CAR_LOCAT_RIGHT(int motor)  ;

#endif
