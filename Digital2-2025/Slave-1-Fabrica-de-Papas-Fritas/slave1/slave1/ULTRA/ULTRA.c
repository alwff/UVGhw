#include "ULTRA.h"
#include <util/delay.h>
#include <avr/interrupt.h>

// TRIG PD5 OUTPUT
// ECO PD6 INPUT

long DISTANCE; 

int DISTANCET;

volatile unsigned long timer0_overflows = 0;
unsigned long DURATION = 0;

void ULTRA_init(void) {
	DDRD |= (1 << TRIG);  // TRIG como salida
	DDRD &= ~(1 << ECO);  // ECO como entrada
	PORTD &= ~(1 << TRIG);

	// Configurar Timer1 para contar pulsos con prescaler 8
	TCCR1B |= (1 << CS11); // Prescaler 8 (cada tick = 0.5µs con 16 MHz)
	TCNT1 = 0; // Reiniciar Timer1
}


void Pulse(void) {
	PORTD |= (1 << TRIG);
	_delay_us(10);
	PORTD &= ~(1 << TRIG);

	while (((PIND >> ECO) & 1) == 0); // Esperar a que ECHO se active

	TCNT1 = 0; // Reiniciar el contador del Timer1
	TCCR1B |= (1 << CS11); // Prescaler 8 (cada tick = 0.5us)

	while ((PIND >> ECO) & 1); // Esperar a que ECHO se desactive

	TCCR1B = 0; // Detener el Timer1

	DISTANCE = (TCNT1 * 0.0085); // Calcular distancia en cm
}

unsigned long pulseIn(uint8_t state, unsigned long timeout) {
	unsigned long startTime = 0;
	unsigned long endTime = 0;

	// Esperar a que el pin ECHO cambie al estado deseado
	unsigned long startTimeout = TCNT1;
	while (((PIND & (1 << ECO)) ? 1 : 0) != state) {
		if ((TCNT1 - startTimeout) > timeout) return 0; // Timeout
	}

	// Iniciar medición del pulso
	startTime = TCNT1;
	while (((PIND & (1 << ECO)) ? 1 : 0) == state) {
		if ((TCNT1 - startTime) > timeout) return 0; // Timeout
	}
	
	// Fin del pulso
	endTime = TCNT1;

	// Calcular duración en µs
	return (endTime - startTime) * 0.5; // Cada tick con prescaler 8 equivale a 0.5µs
}



void PulseOn(void){
	PORTD |= (1 << TRIG); // Enviar pulso
	_delay_us(10);
	PORTD &= ~(1 << TRIG);

	DURATION = pulseIn(1, 50000); // Timeout de 50ms

	if (DURATION > 0) {
		DISTANCET = DURATION / 58; // Convertir a cm
		} else {
		DISTANCET = -1; // Indicar error
	}
}


