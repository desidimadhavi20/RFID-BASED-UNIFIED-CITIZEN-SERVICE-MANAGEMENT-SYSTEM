#ifndef SPI_H
#define SPI_H

#include <stdint.h>

void SPI0_Init(void);
uint8_t SPI0_Transfer(uint8_t data);
void SPI0_CS_Low(void);
void SPI0_CS_High(void);

#endif
