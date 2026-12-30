#ifndef EEPROM_H
#define EEPROM_H

#include <stdint.h>

void EEPROM_Init(void);
void EEPROM_WriteByte(uint16_t addr, uint8_t data);
uint8_t EEPROM_ReadByte(uint16_t addr);
void EEPROM_ReadBuffer(uint16_t addr, uint8_t* buf, uint16_t len);
void EEPROM_WriteBuffer(uint16_t addr, uint8_t* buf, uint16_t len);

#endif
