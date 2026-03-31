/*
 * UART.h
 *
 * Created: 4/02/2025 06:46:06
 *  Author: Ruben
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

void uart_uint8_to_string(uint8_t num);

void UART_Var(float v);

#endif /* UART_H_ */