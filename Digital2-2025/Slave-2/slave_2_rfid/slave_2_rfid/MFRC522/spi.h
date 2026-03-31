/*
 * spi.h
 *
 * Created: 3/03/2025 23:42:12
 *  Author: Ruben
 */ 


#ifndef SPI_H
#define SPI_H

#include "spi_config.h"
#include "stdint.h"

void spi_init();
uint8_t spi_transmit(uint8_t data);

#define ENABLE_CHIP() (SPI_PORT &= (~(1<<SPI_SS)))
#define DISABLE_CHIP() (SPI_PORT |= (1<<SPI_SS))


#endif