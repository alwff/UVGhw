/* Universidad del Valle de Guatemala
Electrónica Digital 2
lab4Slave-Digital2.c
Autor: Alejandra Cardona y Ruben Granados
Hardware: ATMEGA328P
Creado: 18/02/2025
Ultima modificacion: 18/02/2025

****************************************************************** */

// LIBRERIAS

#define F_CPU 16000000 //Frecuencia en la que opera el sistema - 16 MHz

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "SPI/SPI.h"
#include "ADC/ADC.h"
#include "LCD8bits/LCD8bits.h"
#include "UART/UART.h"
#include "I2C/I2C.h"

//Declaraciones
#define SlaveAddress 0x30

uint8_t buffer = 0;
uint8_t contador4bits = 0;  //Contador de 4 bits en 0 - Jugador 1

void initPorts(void);
void setup(void);

//******************************************************************


int main(void)
{
    
	initPorts();
	setup();
	I2C_Slave_Init (SlaveAddress);
	
	sei();
	
    while (1) 
    {
		
		if (buffer == 'R')
		{
			buffer = 0;
		}
		
		
    }
}

ISR(TWI_vect){
	
	uint8_t estado;
	estado = TWSR & 0xFC;
	switch (estado){
		case  0x60:
		case 0x70:
			TWCR |= (1<<TWINT);
			break;
		case 0x80:
		case 0x90:
			buffer = TWDR;
			TWCR |= (1 << TWINT); //Bandera limpia			
			break;
		case 0xA8:
		case 0xB8:
			//TWDR = valorADC;	
			TWDR = contador4bits;
			TWCR = (1 << TWEN) | (1 << TWIE) | (1 << TWINT) | (1 << TWEA); //Envia
 			break;
		default:		
			TWCR |= (1 << TWINT) | (1 << TWSTO); //Libera errores
			break;
	}
	
}

void initPorts(void){
	// Salidas
	DDRC |= (1<< DDC1)|(1<< DDC2)|(1<< DDC3);
	DDRD |= (1<< DDD2)|(1<< DDD3)|(1<< DDD4)|(1<< DDD5)|(1<< DDD6);
	PORTD = 0;
	DDRB |= (1<<DDB5);
}


void setup(void){ //Se utiliza void cuando no se emplean par?metros
	
	cli(); //Deshabilita interrupciones
		
	// Puerto B como salidas
	DDRB = 0xFF;
	PORTB = 0;
	
	//Pines PD3, PD2 como entradas
	DDRD &=  ~(1 << PIND2) | ~(1 << PIND3);
	PORTD |= (1 << PIND2) | (1 << PIND3);
	
	// Interrupción en los pines PD2 y PD3 (PCINT18 y PCINT19)
	PCICR |= (1 << PCIE2); // Habilita interrupciones en el puerto D (PCIE2)
	PCMSK2 |= (1 << PCINT18) | (1 << PCINT19); // Habilita interrupciones en PD2 y PD3

	sei(); // Habilita las interrupciones
		
	}


ISR(PCINT2_vect){
	
	if (!(PIND & (1 << PIND2))) {
		if (contador4bits<=14){
			contador4bits++;
			_delay_ms(250);
			PORTB=contador4bits;

		}
		
				
	}
	else if (!(PIND & (1 << PIND3))) {
		if (contador4bits>=1){
			contador4bits--;
			_delay_ms(250);
			PORTB=contador4bits;
		}
		
	}
}
