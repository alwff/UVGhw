/*
 * lab3S-Digital2.c
 *
 * Created: 2/11/2025 3:46:28 PM
 * Author : Alejandra Cardona y Ruben Granados
 */ 
#define F_CPU 16000000

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "ADC/ADC.h"
#include "SPI/SPI.h"
uint16_t val1 = 0;
uint16_t val2 = 0;

uint8_t leds_val = 0;
void LEDS_PORT(uint8_t mascara);

unsigned char pines[8] = {2, 3, 4, 5, 6, 7, 8, 9};

int main(void)
{
	DDRD |= (1<<2)|(1<<3)|(1<<4)|(1<<5)|(1<<6)|(1<<7);
	DDRB |= (1<<0)|(1<<1);
	PORTD = 0;
	PORTB = 0;
	
	
	SPI_init(SPI_SLAVE_SS, SPI_DATA_ORDER_MSB, SPI_CLOCK_IDLE_HIGH, SPI_CLOCK_FIRST_EDGE);
	SPCR |= (1<<SPIE);
	ADC_init();
	sei();
	
    while (1) 
    {
		//val1 = ADCRead(2);
		//val2 = ADCRead(6);
		//_delay_ms(500);

    }
}


ISR(SPI_STC_vect){
uint8_t spiValor = SPDR;
LEDS_PORT(spiValor);
/*
	uint8_t spiValor = SPDR;
	if (spiValor == 'a')
	{
		SPI_Write(val1/4);
	}
	else if (spiValor == 'b')
	{
		SPI_Write(val2/4);
	}
*/
}

void LEDS_PORT(uint8_t mascara) {
	for(int i = 0; i<8; i++){ // verifica cada posición
		if(mascara&(1<<i)){	// enciende los pines
			uint8_t pin = pines[i];
			if(pin >= 8 && pin <= 13){
				PORTB |= (1 << (pin - 8));
				} else if (pin <= 7){
				PORTD |= (1 << pin);	// coloca el valor en el puerto
			}
			} else { // apaga los pines
			uint8_t pin = pines[i];
			if(pin >= 8 && pin <= 13){
				PORTB &= ~(1 << (pin - 8));
				} else if (pin <= 7){
				PORTD &= ~(1 << pin);
			}
		}
	}
	
}