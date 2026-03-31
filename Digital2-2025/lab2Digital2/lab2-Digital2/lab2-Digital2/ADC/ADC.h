/*
 * ADC.h
 *
 * Created: 2/4/2025 5:09:15 PM
 *  Author: aleja
 */ 


#ifndef ADC_H_
#define ADC_H_

#include <avr/io.h>

//ADC
void ADC_init(void);
uint16_t ADCRead(uint8_t);

#endif /* ADC_H_ */