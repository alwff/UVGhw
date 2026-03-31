/*
 * UART.h
 *
 * Created: 2/9/2025 10:16:58 PM
 *  Author: aleja
 */ 

#ifndef UART_H_
#define UART_H_

#include <avr/io.h>
#include <stdio.h>

void UART_init(void);

unsigned char UART_Read(void);

void UART_Char(unsigned char caracter);

void UART_Write(char* cadena);

// convierte float a string
void float_to_stringu(float num, char *buffer, uint8_t decimales);

void UART_Var(float v);

void uint8_to_string(uint8_t num);

void uint16_to_string(uint16_t num);

void long_to_string(long num);

#endif /* UART_H_ */