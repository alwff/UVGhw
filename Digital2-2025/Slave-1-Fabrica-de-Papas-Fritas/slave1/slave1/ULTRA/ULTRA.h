#ifndef ULTRA_H_
#define ULTRA_H_

#define F_CPU 16000000
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

extern long DISTANCE;  // Referencia a la variable global (no se define aquí)


extern int DISTANCET;


#define TRIG PD4
#define ECO PD6

void ULTRA_init(void);
void Pulse(void);
unsigned long pulseIn(uint8_t state, unsigned long timeout);
void PulseOn(void);


#endif /* ULTRA_H_ */