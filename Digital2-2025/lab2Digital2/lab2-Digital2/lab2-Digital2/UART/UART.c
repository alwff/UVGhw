/*
 * UART.c
 *
 * Created: 2/9/2025 10:16:52 PM
 *  Author: aleja
 */ 

#include "UART.h"

/*
******************************************************************

CONFIGURACION DEL UART Y SUS FUNCIONES DE ESCRITURA Y LECTURA

******************************************************************
*/



void initUART09600(void){
	//Configurando los pines RX y TX
	DDRD &= ~(1<<DDD0); //D0 RX como entrada
	DDRD |= (1<<DDD1); //D1 TX como salida
	
	//Se define el modo de trabajo
	UCSR0A = 0;
	UCSR0A |= (1<<U2X0); // Usando el registro de control A. Se configura en Modo Fast U2X0 = 1
	
	//Se configura el registro de control B
	UCSR0B = 0;
	UCSR0B |= (1<<RXCIE0); // Se habilita la interrupcion ISR RX
	UCSR0B |= (1<<RXEN0); // Se habilita RX
	UCSR0B |= (1<<TXEN0); // Se habilita TX
	
	//Se configura el registro de control C
	//Se define el frame
	UCSR0C = 0;
	UCSR0C = (1<<UCSZ01)| (1<<UCSZ00); // Define el numero de bits de data en el frame del receiver y el transmitter
	
	//Calculos
	//UBRRn=(fosc/mhz*BAUD)-1
	//BAUD=(fosc/mhz*(UBRRn+1))
	//Error%=((BAUDcalculado/BAUD)-1)*100%
	//Usando fosc de 16 MHZ
	//UBRRn = 207
	//BAUDRATE = 9600 Velocidad de comunicacion serial

	UBRR0 = 207;
}

//Funcion para escribir lineas completas
void writeTextUART(char* text){
	uint8_t i;
	for (i=0; text[i]!='\0'; i++){ //Inicia en 0 y para cuando sea nulo \0 -- Caracter Evaluar nueva linea POSTLAB
		while(!(UCSR0A&(1<<UDRE0)));
		UDR0 = text[i]; //Barre todo el arreglo hasta acabar
	}
	
}

char readUART(void) {
	while (!(UCSR0A & (1 << RXC0))); // Espera data
	return UDR0;
}

//Convierte lo recibido por el buffer en un entero para moder mostrarlo en el puerto
int intforport(char bufferRX_copia){
	return bufferRX_copia - '0';
}