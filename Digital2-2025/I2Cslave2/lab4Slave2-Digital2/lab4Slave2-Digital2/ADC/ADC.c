/*
 * ADC.c
 *
 * Created: 2/4/2025 5:08:47 PM
 *  Author: aleja
 */ 

#include "ADC.h"

void ADC_init(void){
	ADMUX |= (1<<REFS0);	// referencia VCC
	ADMUX &= ~(1<<REFS1);
	ADMUX |= (1<<ADLAR);	// 8 bits (Left Adjust Result)
	ADCSRA |= (1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0); 	// Prescaler 128 > 16M/128 = 125KHz
	ADCSRA |= (1<<ADEN);	// ADC encendido
}
uint8_t ADCRead(uint8_t canal){
	ADMUX = (ADMUX & 0xF8) | (canal & 0x07);	// selección de canal
	ADCSRA |= (1<<ADSC);	// inicia conversión
	while((ADCSRA)&(1<<ADSC));	// hasta finalizar conversión
	return ADCH;
}
