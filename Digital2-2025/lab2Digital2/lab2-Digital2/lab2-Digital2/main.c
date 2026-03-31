/* Universidad del Valle de Guatemala
Electrónica Digital 2
lab2-Digital2.c
Autor: Alejandra Cardona
Hardware: ATMEGA328P
Creado: 04/02/2025
Ultima modificacion: 04/02/2025

****************************************************************** */

// LIBRERIAS

#define F_CPU 16000000 //Frecuencia en la que opera el sistema - 16 MHz

#include <avr/io.h>
#include <stdint.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include <util/delay.h>


#include "ADC/ADC.h"
#include "LCD8bits/LCD8bits.h"
#include "UART/UART.h"


//Variable Formato: Tipo nombre = Valor

//Almacenar valor de ADC como un string
char adcB1[10];  // Buffer to store ADC value as string
char adcB2[10];  // Buffer to store ADC value as string
char bufferUART[10];


int contadorUART = 0; //Almacena el contador del UART

void updateLCD(uint16_t valorADC1, uint16_t valorADC2, int contadorUART);


//******************************************************************

void setup(void);
void writeMenu(void);


int main(void){ //Funcion main
	
	setup();
	 
	_delay_ms(10);
	
	writeMenu();

	
	//LOOP 
	while (1){	
		
		uint16_t valorADC1 = ADCRead(2);  // Lee ADC del canal 2
		uint16_t valorADC2 = ADCRead(5);  // Lee ADC del canal 5
		
        updateLCD(valorADC1, valorADC2, contadorUART);


		_delay_ms(500);  // Espera entre leidas

			
	}

	

	
}

void setup(void){ //Se utiliza void cuando no se emplean par?metros
	
	cli(); //Deshabilita interrupciones
	
	initLCD8bits();
	ADC_init();
	initUART09600();
	
	sei(); // Habilita las interrupciones 
	
	
}

//Escribe el menu para UART
void writeMenu(){
	writeTextUART("\n Bienvenido! \n");
	writeTextUART("\n Envia - para decrementar el contador y + para incrementarlo \n");
}

void updateLCD(uint16_t valorADC1, uint16_t valorADC2, int contadorUART){
	
	
	//A2 (PC2) y A5 (PC5)
	itoa(valorADC1, adcB1, 10);  // Convierte ADC a string
	itoa(valorADC2, adcB2, 10);  // Convierte ADC a string
	itoa(contadorUART, bufferUART, 10); // Convierte integer a string

	LCD_SetCursor(1,1);
	LCD_String("ADC2");
	LCD_SetCursor(2,1);
	LCD_String("    ");  // Display clear
	LCD_SetCursor(2,1);
	LCD_String(adcB1);  // Display ADC

	LCD_SetCursor(1,6);
	LCD_String("ADC5");
	LCD_SetCursor(2,6);
	LCD_String("    ");  // Display clear
	LCD_SetCursor(2,6);
	LCD_String(adcB2);  // Display ADC

	LCD_SetCursor(1,11);
	LCD_String("SENSOR");
	LCD_SetCursor(2,11);
	LCD_String("      "); // Clear previous value
	LCD_SetCursor(2, 11);
	LCD_String(bufferUART);   // Display new counter value
	
}

ISR(USART_RX_vect) {
	char charRecibido = UDR0;
	if (charRecibido == '+') {
		contadorUART++;
		} else if (charRecibido == '-') {
		contadorUART--;
	}
}