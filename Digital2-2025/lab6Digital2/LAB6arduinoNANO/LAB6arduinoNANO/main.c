/* Universidad del Valle de Guatemala
Electrónica Digital 2
Lab6arduinoNANO.c
Autor: Alejandra Cardona
Hardware: ATMEGA328P
Creado: 25/03/2025
Ultima modificacion: 25/03/2025

****************************************************************** */

// LIBRERIAS

#define F_CPU 16000000 //Frecuencia en la que opera el sistema - 16 MHz

#include <avr/io.h>
#include <stdint.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "UART/UART.h"

//Variable Formato: Tipo nombre = Valor


//******************************************************************

void setup(void);

int main(void){ //Funcion main
	
	setup();
	UART_init();

	//LOOP 
	while (1){

		
	}
	
}

void setup(void){ //Se utiliza void cuando no se emplean par?metros
	
	cli(); //Deshabilita interrupciones
	
	//Pines PC0, PC1, PC2, PC3, PC4, PC5 como entradas
	DDRC &= ~((1 << PINC0) | (1 << PINC1) | (1 << PINC2) | (1 << PINC3) | (1 << PINC4)| (1 << PINC5));
	PORTC |= (1 << PINC0) | (1 << PINC1) | (1 << PINC2) | (1 << PINC3) | (1 << PINC4) | (1 << PINC5);
	
	
	// Interrupcion 
	PCICR |= (1<<PCIE1); // PCIE1 para puerto C de 7:0
	PCMSK1 |= ( (1 << PCINT8) | (1 << PCINT9) | (1 << PCINT10) | (1 << PCINT11) | (1 << PCINT12) | (1 << PCINT13));// Habilita la interrupcion en el puerto C -- PCMSK1 corresponde al puerto C de pines 7:0
	
	sei(); // Habilita las interrupciones 
	
}

//Interrupciones


ISR(PCINT1_vect){
	
	if (!(PINC & (1 << PINC0))) {
		 UART_Char('U');
		 _delay_ms(50);
	}
	
	if (!(PINC & (1 << PINC1))) {
		UART_Char('D');
		_delay_ms(50);
	}
	
	if (!(PINC & (1 << PINC2))) {
		UART_Char('L');
		_delay_ms(50);
	}
	
	if (!(PINC & (1 << PINC3))) {
		UART_Char('R');
		_delay_ms(50);
	}
	
	if (!(PINC & (1 << PINC4))) {
		UART_Char('A');
		_delay_ms(50);
	}
	
	if (!(PINC & (1 << PINC5))) {
		UART_Char('B');
		_delay_ms(50);
	}    
	    
    }