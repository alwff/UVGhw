/*
 * SPI.c
 *
 * Created: 2/11/2025 4:52:42 PM
 *  Author: aleja
 */ 
#include "SPI.h"

void SPI_init(type sType, data_order sDataOrder, clock_polar sClockPolar, clock_phase sClockPhase){
	if (sType&0b00010000){
		DDRB |= (1<<3)|(1<<5)|(1<<2); // MOSI, SCK, SS
		DDRB &= ~(1<<4); // MISO
		SPCR |= (1<<MSTR); // MASTER
		
		uint8_t val = sType & 0b00000111;
		switch(val){
			case 0:
			SPCR &= ~((1<<SPR1)|(1<<SPR0));
			SPSR |= (1<<SPI2X);
			break;
			case 1:
			SPCR &= ~((1<<SPR1)|(SPR0));
			SPSR &= ~(1<<SPI2X);
			break;
			case 2:
			SPCR |= (1<<SPR0);
			SPCR &= ~(1<<SPR1);
			SPSR |= (1<<SPI2X);
			break;
			case 3:
			SPCR |= (1<<SPR0);
			SPCR &= ~(1<<SPR1);
			SPCR &= ~(1<<SPI2X);
			break;
			case 4:
			SPCR &= ~(1<<SPR0);
			SPCR |= (1<<SPR1);
			SPCR |= (1<<SPI2X);
			break;
			case 5:
			SPCR &= ~(1<<SPR0);
			SPCR |= (1<<SPR1);
			SPSR &= ~ (1<<SPI2X);
			
			break;
			case 6:
			SPCR |= (1 << SPR0)|(1<<SPR1);
			SPSR &= ~(1<<SPI2X);
			break;
		}
		} else {
		DDRB |= (1<<4);
		DDRB &= ~((1<<3)|(1<<5)|(1<<2));
		SPCR &= ~(1<<MSTR);
	}
	SPCR |= (1<<SPE)|sDataOrder|sClockPolar|sClockPhase;
}

void SPI_Write(uint8_t data){
	SPDR = data;
}

char SPI_Read(){
	while(!(SPSR&(1<<SPIF)));
	return(SPDR);
}