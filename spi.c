#include <lpc214x.h>
#include "spi.h"

void SPI0_Init(void) {
    PINSEL0 |= 0x00001500; // Configure P0.4, 0.5, 0.6 as SPI0
    IODIR0 |= (1 << 7);    // P0.7 as CS output
    IOSET0 = (1 << 7);     // CS high
    
    S0SPCCR = 8;           // Bit rate
    S0SPCR = 0x20;         // Master mode, 8 bits, SPI mode 0
}

uint8_t SPI0_Transfer(uint8_t data) {
    S0SPDR = data;
    while (!(S0SPSR & 0x80)); // Wait for transfer complete
    return S0SPDR;
}

void SPI0_CS_Low(void) { IOCLR0 = (1 << 7); }
void SPI0_CS_High(void) { IOSET0 = (1 << 7); }
