#ifndef __ENCODER_H
#define __ENCODER_H

#include "gpio.h"
#include "tim.h"
#include "oled.h"
#include "stdio.h"

void Read(void);
void ENCODER_Init(void);
void SUM1(void);
void READ_1(float *Encoder_Left_BEFORE,float *Encoder_Right_BEFORE,float *Encoder_Left_FRONT,float *Encoder_Right_FRONT);
void s(float *x1,float *x2,float *x3,float *x4);
void X1_AND_X2(float *location_X,float *location_y);
void X1_AND_X2_ZERO(float *location_X,float *location_y);
void X1_AND_X2_ENCODER(float *location);

#endif
