/*
 * LCD8bits.h
 *
 * Created: 2/4/2025 11:07:27 AM
 *  Author: aleja
 */ 


#ifndef LCD8BITS_H_
#define LCD8BITS_H_

#define F_CPU 16000000
#include <avr/io.h>
#include <util/delay.h>

//#define E (1<<PORTB3) // D11

//Inicializar LCD 8 bits
void initLCD8bits(void);
//Funcion para colocar en el puerto un valor 
void LCD_PORT(char a);
//Funcion para enviar un comando
void LCD_COMMAND(char a);
//Funcion para enviar un caracter
void LCD_WriteChar(char c);
//Funcion para enviar una cadena
void LCD_String(char *a);
//Desplazar a la derecha
void LCD_ShiftR(void);
//Desplazar a la izquierda
void LCD_ShiftL(void);
//Set cursor
void LCD_SetCursor(char f, char c);

#endif /* LCD8BITS_H_ */