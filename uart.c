#include <lpc214x.h>
#include "uart.h"

void UART0_Init(uint32_t baudrate) {
    PINSEL0 |= 0x00000005; // Enable TXD0 and RXD0
    U0LCR = 0x83;          // 8 bits, no Parity, 1 Stop bit, DLAB=1
    
    // For 9600 baud @ 15MHz PCLK
    U0DLL = 98; 
    U0DLM = 0;
    
    U0LCR = 0x03;          // DLAB = 0
}

void UART0_Write(char data) {
    while (!(U0LSR & 0x20)); // Wait for THRE
    U0THR = data;
}

void UART0_Write_String(char* str) {
    while (*str) {
        UART0_Write(*str++);
    }
}

char UART0_Read(void) {
    while (!(U0LSR & 0x01)); // Wait for RDR
    return U0RBR;
}

uint8_t UART0_Available(void) {
    return (U0LSR & 0x01);
}
