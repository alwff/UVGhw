/*
 * LCD8bits.c
 *
 * Created: 2/4/2025 11:07:14 AM
 *  Author: aleja
 */ 

#include "LCD8bits.h"

//Inicializar LCD 8 bits
void initLCD8bits(void){
	//
	DDRD |= (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7);
	PORTD = 0;
	DDRB |= (1 << 0) | (1 << 1) | (1 << 3) | (1 << 4);
	PORTB = 0;
	//RS pb4 y E pb3
	_delay_ms(5);
	LCD_COMMAND(0x38); //Set
	_delay_ms(5);
	LCD_COMMAND(0x0C); //Display On
	_delay_ms(10);
	LCD_COMMAND(0x06); //Entry mode
	_delay_ms(10);
	LCD_COMMAND(0x01); //Clear Display
	_delay_ms(20);
	
}

//Funcion para enviar un comando
void LCD_COMMAND(char a){
	//RS = 0
	PORTB &= ~(1<<PORTB4);
	LCD_PORT(a);
	//EN=1 -- E=1
	PORTB |= (1<<PORTB3);
	_delay_ms(2);
	PORTB &= ~(1<<PORTB3);
}

//Funcion para colocar en el puerto un valor
void LCD_PORT(char a){
	
	if (a & (1 << 0))
	//D0 = 1
	PORTD |= (1<<PORTD2);
	else
	//D0 = 0
	PORTD &= ~(1<<PORTD2);
	
	if (a &  (1 << 1))
	//D1 = 1
	PORTD |= (1<<PORTD3);
	else
	//D1 = 0
	PORTD &= ~(1<<PORTD3);
	
	if (a &  (1 << 2))
	//D2 = 1
	PORTD |= (1<<PORTD4);
	else
	//D2 = 0
	PORTD &= ~(1<<PORTD4);
	
	if (a &  (1 << 3))
	//D3 = 1
	PORTD |= (1<<PORTD5);
	else
	//D3 = 0
	PORTD &= ~(1<<PORTD5);
	
	if (a &  (1 << 4))
	//D4 = 1
	PORTD |= (1<<PORTD6);
	else
	//D4 = 0
	PORTD &= ~(1<<PORTD6);
	
	if (a &  (1 << 5))
	///D5 = 1
	PORTD |= (1<<PORTD7);
	else
	//D5 = 0
	PORTD &= ~(1<<PORTD7);
	
	if (a &  (1 << 6))
	//D6 = 1
	PORTB |= (1<<PORTB0);
	else
	//D6 = 0
	PORTB &= ~(1<<PORTB0);
	
	if (a &  (1 << 7))
	//D7 = 1
	PORTB |= (1<<PORTB1);
	else
	//D7 = 0
	PORTB &= ~(1<<PORTB1);
	
}

//Funcion para enviar un caracter
void LCD_WriteChar(char c){

	// RS = 1; // => RS = 1 // Dato en el puerto lo va interpretar como CARACTER (DATO)
	PORTB |= (1 << PORTB4);
	
	LCD_PORT(c);
	
	// EN = 1; // => E = 1
	PORTB |= (1<<PORTB3);
	_delay_ms(4);
	// EN = 0; // => E = 0
	PORTB &= ~(1<<PORTB3);

}

//Funcion para enviar una cadena
void LCD_String(char *a){
	 while (*a)
	 {
		 LCD_WriteChar(*a);
		 a++;
	 }
	//int i;
	//for (i = 0; a[i] != '\0'; i++) {
	//LCD_WriteChar(a[i]);
	//}
}
//Desplazar a la derecha
void LCD_ShiftR(void){
	 LCD_COMMAND(0x01);
	 LCD_COMMAND(0x0C);
}
//Desplazar a la izquierda
void LCD_ShiftL(void){
	 LCD_COMMAND(0x01);
	 LCD_COMMAND(0x08);
}
//Set cursor
void LCD_SetCursor(char f, char c){
	// Establecer el cursor
		char temp = 0x80;
		if (f == 1) {
			temp = 0x80 + c - 1;
		}
		else if (f == 2)
		{
			temp = 0xC0 + c - 1;
		}
		else{
			return;
		}
		LCD_COMMAND(temp);	
	}
