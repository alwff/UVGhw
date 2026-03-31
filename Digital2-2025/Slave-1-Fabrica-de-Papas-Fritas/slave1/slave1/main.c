//***************************************************************************
// Universidad del Valle de Guatemala
// IE2023: Programación de Microcontroladores
// Hardware: ATMEGA328P
// Created: 25/02/2025
//***************************************************************************
// PROYECTO 1 - SLAVE 1
// Ruben Granados y Alejandra Cardona
//***************************************************************************

#define F_CPU 16000000
#include <util/delay.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include "ServoControl/ServoControl.h"
#include "UART/UART.h"
#include "ULTRA/ULTRA.h"

#define SlaveAddress 0x30
uint8_t buffer = 0;
uint8_t send_dist = 0;
int totalD = 0;

int main(void)
{
	UART_init();
	I2C_Slave_Init (SlaveAddress);
	
	ULTRA_init();
	PWM_init_Timer0();
	servo_write_Timer0(0);
	sei();
	
	while (1)
	{
		PulseOn();
		
		if (buffer == 's'){
		buffer = 0;
		servo_write_Timer0(0);
		} else if (buffer == 'S'){
			buffer = 0;
			servo_write_Timer0(180);
		}
			
		if ((DISTANCET <= 30) && (DISTANCET >= 2)){
			//if(DISTANCET <= 5){
				//UART_Write("on: ");
				//uint8_to_string(DISTANCET);
				//UART_Char('\n');
				//servo_write_Timer0(180);
				//_delay_ms(2000);
				//servo_write_Timer0(0);
				//} else {
				//servo_write_Timer0(0);
				//UART_Write("off: ");
				//uint8_to_string(DISTANCET);
				//UART_Char('\n');
				for(int i=0; i<5; i++){
					totalD = totalD + DISTANCET;
				}
			//}
			send_dist =  totalD/5;
			} else {
			//UART_Write("off: ");
			//uint8_to_string(DISTANCET);
			//UART_Char('\n');
		}
		
		//_delay_ms(500);
		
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
		TWDR = send_dist;
		TWCR = (1 << TWEN) | (1 << TWIE) | (1 << TWINT) | (1 << TWEA); //Envia
		break;
		default:
		TWCR |= (1 << TWINT) | (1 << TWSTO); //Libera errores
		break;
	}
	
}