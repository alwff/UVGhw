/*
 * Master_Nano.c
 *
 * Created: 25/02/2025 14:50:10
 * Author : Ruben
 */ 

#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include "UART/UART.h"
#include "LCD_8b/LCD_8b.h"
#include "I2C/I2C.h"

#define slave_1 0x30
#define slave_2 0x40
#define LM75_ADDR 0x48  // Dirección del sensor 

uint8_t temp;
uint8_t bufferI2C;
uint8_t valorI2C = 0;

uint8_t MSB, LSB;
int16_t raw_temp;

float temperatura = 0;
uint8_t distancia = 0;
uint8_t servo_pos = 0;
uint8_t motor_dc = 0;

uint8_t rfid_status = 3;
uint8_t online_access = 0;

uint16_t dato = 0; // lectura de UART

float temp_LM75(uint8_t);

void read_UART(void);

// temperatura, distancia, servomotor, motor DC
void disp_val(float, uint8_t, uint8_t, uint8_t);
// Envío UART
void send_val(float, uint8_t, uint8_t, uint8_t, uint8_t);

// acceso por RFID
void disp_acceso(uint8_t rfid_status);

int main(void) {
	I2C_Master_Init(100000, 1);  // Inicializa I2C a 100kHz
	UART_init();
	initLCD8();
	LCD8_Set_Cursor(0,0);
	LCD8_Write_String("Iniciando...");
	_delay_ms(2000);
	LCD8_Clear();
	
	DDRD |= (1<<2);

	while(1) {
		read_UART();
		
		//---------------------------------------------
		// Imprimir en pantalla LCD
		//---------------------------------------------
		disp_val(temperatura, distancia, servo_pos, motor_dc);
		if(rfid_status <= 2){
			disp_acceso(rfid_status);
		}
		
		if(online_access == 0){
			if (distancia<=19 && distancia>= 17) {
				PORTD|=(1<<2);
				motor_dc = 0;
				if(temperatura >= 35){
					motor_dc = 1;
				}
				
				} else {
				PORTD &=~(1<<2);
			}
			if (distancia<=10 && distancia >= 8){
				motor_dc = 0;
			}
			
		}
		
		//---------------------------------------------
		// lectura temperatura
		//---------------------------------------------
		temperatura = temp_LM75(LM75_ADDR);
		//UART_Write("T: ");
		//uart_uint8_to_string(temperatura);
		//UART_Char('\n');
		//UART_Write("D: ");
		//uart_uint8_to_string(distancia);
		//UART_Char('\n');
		
		_delay_ms(50);
		//---------------------------------------------
		// lectura y escritura distancia y servomotor
		//---------------------------------------------
		I2C_Master_Start();
		// escritura
		bufferI2C = slave_1 << 1 & 0b11111110;
		temp = I2C_Master_Write(bufferI2C);
		if(temp != 1){
			I2C_Master_Stop();
			} else {
				if(online_access){
					if (servo_pos == 1){
						I2C_Master_Write('S');
						I2C_Master_Stop();
						} else {
						I2C_Master_Write('s');
						I2C_Master_Stop();
					}
				} else if (distancia<=9 && distancia >= 7){
				I2C_Master_Write('S');
				I2C_Master_Stop();
			}
			else {
				I2C_Master_Write('s');
				I2C_Master_Stop();
			}
			
		}
		_delay_ms(10);
		I2C_Master_Start();
		//Lectura
		bufferI2C=slave_1 << 1 | 0b00000001; //Bit menos significativo en 1 para leer
		temp = I2C_Master_Write(bufferI2C);
		if (temp != 1){
			I2C_Master_Stop();
			} else{
			TWCR = (1<<TWINT)|(1<<TWEN); //Activar pines de lectura
			while (!(TWCR & (1<<TWINT))); //Espera flag
			distancia = TWDR;
			I2C_Master_Stop();
		}
		
		//---------------------------------------------
		// lectura y escritura RFID y Motor DC
		//---------------------------------------------
		I2C_Master_Start();
		// escritura
		bufferI2C = slave_2 << 1 & 0b11111110;
		temp = I2C_Master_Write(bufferI2C);
		if(temp != 1){
			I2C_Master_Stop();
			} else {
			if (motor_dc == 1){
				I2C_Master_Write('M');
				I2C_Master_Stop();
				} else {
				I2C_Master_Write('m');
				I2C_Master_Stop();
			}
		}
		_delay_ms(10);
		
		I2C_Master_Start();
		//Lectura
		bufferI2C = slave_2 << 1 | 0b00000001; //Bit menos significativo en 1 para leer
		temp = I2C_Master_Write(bufferI2C);
		if (temp != 1){
			I2C_Master_Stop();
			} else{
			TWCR = (1<<TWINT)|(1<<TWEN); //Activar pines de lectura
			while (!(TWCR & (1<<TWINT))); //Espera flag
			rfid_status = TWDR;
			I2C_Master_Stop();
		}
		_delay_ms(10);
		send_val(temperatura, distancia, servo_pos, motor_dc, rfid_status);
	}
}

float temp_LM75(uint8_t ADDR){
	I2C_Master_Start();
	if (I2C_Master_Write((ADDR << 1) | 0) != 1) {  // Escribir dirección con W
		I2C_Master_Stop();
	}

	I2C_Master_Write(0x00);  // Registro de temperatura
	I2C_Master_Stop();
	_delay_ms(20);

	I2C_Master_Start();
	if (I2C_Master_Write((ADDR << 1) | 1) != 1) {  // Leer datos
		I2C_Master_Stop();
	}

	I2C_Master_Read(&MSB, 1);  // Leer MSB con ACK
	I2C_Master_Read(&LSB, 0);  // Leer LSB con NACK
	I2C_Master_Stop();
	_delay_ms(20);

	// Convertir datos a temperatura real
	raw_temp = (MSB << 8) | LSB;
	raw_temp >>= 5;
	temperatura = raw_temp * 0.125;
	
	return temperatura;
}

// temperatura, distancia, servomotor, motor DC
void disp_val(float t, uint8_t d, uint8_t s, uint8_t m){
	//LCD8_Clear();
	// Mostrar temperatura
	LCD8_Set_Cursor(0,0);
	LCD8_Variable(t, 2);
	LCD8_Write_Char(' ');
	LCD8_Write_Char(0xDF);
	LCD8_Write_String("C");
	
	// Mostrar distancia
	if (d <= 9){
		LCD8_Set_Cursor(0, 1);
		LCD8_Write_Char(' ');
		LCD8_Variable_U(d);
	} else {
		LCD8_Set_Cursor(0, 1);
		LCD8_Variable_U(d);
	}
	LCD8_Set_Cursor(3, 1);
	LCD8_Write_String("cm");
	
	// Mostrar estado del Servomotor
	LCD8_Set_Cursor(10, 0);
	LCD8_Write_String("S:");
	if (s){
		LCD8_Write_String("180");
		LCD8_Write_Char(0xDF);
	} else {
		LCD8_Write_String("  0");
		LCD8_Write_Char(0xDF);
	}
	
	// Mostrar estado del Motor DC
	LCD8_Set_Cursor(10, 1);
	LCD8_Write_String("M:");
	if (m){
		LCD8_Write_String(" RUN");
	} else {
		LCD8_Write_String("STOP");
	}
}
// acceso por RFID
void disp_acceso(uint8_t rfid_status){
	//LCD8_Clear();
	switch (rfid_status) {
		case 0:
		motor_dc = 0;
		LCD8_Clear();
		LCD8_Set_Cursor(0,0);
		LCD8_Write_String("ACCESO");
		LCD8_Set_Cursor(7, 1);
		LCD8_Write_String("DENEGADO");
		_delay_ms(3000);
		LCD8_Clear();
		break;
		
		case 1:
		LCD8_Clear();
		LCD8_Set_Cursor(0,0);
		LCD8_Write_String("Bienvenido");
		LCD8_Set_Cursor(7, 1);
		LCD8_Write_String("RUBEN");
		_delay_ms(3000);
		motor_dc = 1;
		LCD8_Clear();
		break;
		
		case 2:
		LCD8_Clear();
		LCD8_Set_Cursor(0,0);
		LCD8_Write_String("Bienvenida");
		LCD8_Set_Cursor(7, 1);
		LCD8_Write_String("ALEJANDRA");
		_delay_ms(3000);
		motor_dc = 1;
		LCD8_Clear();
		break;
		
		case 3:
		//LCD8_Set_Cursor(0,0);
		//LCD8_Write_String("nada");
		//LCD8_Set_Cursor(7, 1);
		//LCD8_Write_String("nada");
		break;
		
		default:
		//LCD8_Set_Cursor(6,0);
		//LCD8_Write_String("ACCESO");
		//LCD8_Set_Cursor(7, 1);
		//LCD8_Write_String("DENEGADO");
		break;
	}
}

// Comandos y valores por UART
void send_val(float t, uint8_t d, uint8_t s, uint8_t m, uint8_t r){
	UART_Char('t');
	UART_Var(t);
	UART_Char(' ');
	
	UART_Char('d');
	UART_Var(d);
	UART_Char(' ');
	
	UART_Char('s');
	UART_Var(s);
	UART_Char(' ');
	
	UART_Char('m');
	UART_Var(m);
	UART_Char(' ');
	
	UART_Char('r');
	UART_Var(r);
	UART_Char(' ');
}

void read_UART(void){
	dato = UART_Read();
	if (dato != 0){
		if (dato == 'A'){
			online_access = 1;
			PORTB |= (1<<5);
			LCD8_Clear();
			LCD8_Set_Cursor(4,0);
			LCD8_Write_String("ONLINE");
			_delay_ms(1500);
			LCD8_Clear();
			} else if (dato == 'a'){
			online_access = 0;
			PORTB &= ~(1<<5);
			LCD8_Clear();
			LCD8_Set_Cursor(4,1);
			LCD8_Write_String("OFFLINE");
			_delay_ms(1500);
			LCD8_Clear();
		}
		if (online_access){
			switch(dato){
				case 'B':
				servo_pos = 1;
				break;
				
				case 'b':
				servo_pos = 0;
				break;
				
				case 'C':
				motor_dc = 1;
				break;
				
				case 'c':
				motor_dc = 0;
				break;
			}
		}
		
	}
}

