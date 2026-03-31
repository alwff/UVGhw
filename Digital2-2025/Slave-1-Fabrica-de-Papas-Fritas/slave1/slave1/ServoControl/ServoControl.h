#ifndef SERVOCONTROL_H_
#define SERVOCONTROL_H_

#include <avr/io.h>

void PWM_init(void);
void servo_writeA(float servo180a);
void servo_writeB(float servo180b);

void PWM_init_Timer0(void);
void servo_write_Timer0(uint8_t angle);
float map(float x, float in_min, float in_max, float out_min, float out_max);

#endif /* SERVOCONTROL_H_ */