#ifndef __PID_COUNTER_H
#define __PID_COUNTER_H

#include "PID.h"
#include "jy901.h"
#include "oled.h"
#include "stdio.h"
#include "ENCODER.h"
#include "Grayscal_estimate.h"

void PID_COUNTER_STR(void);

void PID_compound(int MOTO);

void Grayscal_PID_counter(int MOTOR1,int MOTOR2,float *Grayscal_amend);

void PID_compound_Grayscal(int motor);
void PID_SP(float  MOTOR);//´¿ËÙ¶È»·
#endif



