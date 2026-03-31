/*
 * UART.h
 *
 * Created: 2/9/2025 10:16:58 PM
 *  Author: aleja
 */ 


#ifndef UART_H_
#define UART_H_

#define F_CPU 16000000
#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>

void initUART09600(void); //Configuracion UART
void writeTextUART(char* text); //Puntero
char readUART(void); //Lee lo recibido
int intforport(char bufferRX); //Convertir de char a int

#endif /* UART_H_ */