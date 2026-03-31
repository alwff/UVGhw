/*
 * slave_2_rfid.c
 *
 * Created: 3/03/2025 22:40:24
 * Author : Ruben
 */ 

#define F_CPU 16000000
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "UART/UART.h"
#include "MFRC522/spi.h"
#include "MFRC522/MFRC522.h"
#include "I2C/I2C.h"

uint8_t SelfTestBuffer[64];

uint8_t ruben[] = {0xAA, 0x3B, 0xE4, 0x81};
uint8_t alejandra[] = {0xEB, 0xBE, 0x25, 0x0D};
	
uint8_t all_match_r = 1;
uint8_t all_match_a = 1;

uint8_t Byte = 0;

#define SlaveAddress 0x40
uint8_t buffer = 0;
uint8_t send_user = 0;

int main()
{
	DDRD |= (1 << 3);
	
	I2C_Slave_Init (SlaveAddress);  

	uint8_t byte;
	uint8_t str[MAX_LEN];
	UART_Init();
	
	spi_init();
	
	//init reader
	mfrc522_init();
	
	byte = mfrc522_read(ComIEnReg);
	mfrc522_write(ComIEnReg,byte|0x20);
	byte = mfrc522_read(DivIEnReg);
	mfrc522_write(DivIEnReg,byte|0x80);
	
	sei();
	
	while(1){
		
		if (buffer == 'm'){
			buffer = 0;
			PORTD &= ~(1 << 3);
			} else if (buffer == 'M'){
				buffer = 0;
				PORTD |= (1 << 3);
			
		}
		
		byte = mfrc522_request(PICC_REQALL,str);
		send_user = 3; // nada recibido
		//UART_Write("byte: ");
		//uint8_to_string(byte);
		//UART_Char('\n');
		
		if(byte == CARD_FOUND)
		{
			byte = mfrc522_get_card_serial(str);
			if(byte == CARD_FOUND)
			{
				//for(byte=0;byte<=3;byte++){
					//uint8_to_string(str[byte]);
					//UART_Char('\n');
				//}
				for (byte = 0; byte <= 3; byte++) {
					uint8_to_string(str[byte]);  // imprimir en uart
					UART_Char('\n');  
					
					// Comparar para Ruben
					if (str[byte] != ruben[byte]) {
						all_match_r = 0;  
						
					}
					// Comparar para Alejandra
					if (str[byte] != alejandra[byte]) {
						all_match_a = 0;
						
					}
				}
				// determinación de usuario
				if (all_match_r) {
					send_user = 1;
					UART_Write("Bienvenido Ruben");
					UART_Char('\n');
					} else if (all_match_a){
						send_user = 2;
						UART_Write("Bienvenida Alejandra");
						UART_Char('\n');
					} else {
					UART_Write("Acceso denegado");
					send_user = 0;
					all_match_a = 1;
					all_match_r = 1;
					UART_Char('\n');
				}
				UART_Char('\n');
				//_delay_ms(1000);
			}
			else
			{
				UART_Write("error ");
			}
		}
		
		_delay_ms(50);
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
		TWDR = send_user;
		TWCR = (1 << TWEN) | (1 << TWIE) | (1 << TWINT) | (1 << TWEA); //Envia
		break;
		default:
		TWCR |= (1 << TWINT) | (1 << TWSTO); //Libera errores
		break;
	}
	
}