#ifndef UART_H
#define UART_H

#include <stdint.h>

void UART0_Init(uint32_t baudrate);
void UART0_Write(char data);
void UART0_Write_String(char* str);
char UART0_Read(void);
uint8_t UART0_Available(void);

#endif
