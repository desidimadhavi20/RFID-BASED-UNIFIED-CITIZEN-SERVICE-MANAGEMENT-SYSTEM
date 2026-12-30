#include "spi.h"
#include "eeprom.h"

#define CMD_WREN  0x06
#define CMD_WRITE 0x02
#define CMD_READ  0x03
#define CMD_RDSR  0x05

void EEPROM_Init(void) {
    SPI0_Init();
}

void EEPROM_WaitBusy(void) {
    uint8_t status;
    do {
        SPI0_CS_Low();
        SPI0_Transfer(CMD_RDSR);
        status = SPI0_Transfer(0xFF);
        SPI0_CS_High();
    } while (status & 0x01);
}

void EEPROM_WriteByte(uint16_t addr, uint8_t data) {
    SPI0_CS_Low();
    SPI0_Transfer(CMD_WREN);
    SPI0_CS_High();
    
    SPI0_CS_Low();
    SPI0_Transfer(CMD_WRITE);
    SPI0_Transfer((addr >> 8) & 0xFF);
    SPI0_Transfer(addr & 0xFF);
    SPI0_Transfer(data);
    SPI0_CS_High();
    
    EEPROM_WaitBusy();
}

uint8_t EEPROM_ReadByte(uint16_t addr) {
    uint8_t data;
    SPI0_CS_Low();
    SPI0_Transfer(CMD_READ);
    SPI0_Transfer((addr >> 8) & 0xFF);
    SPI0_Transfer(addr & 0xFF);
    data = SPI0_Transfer(0xFF);
    SPI0_CS_High();
    return data;
}

void EEPROM_ReadBuffer(uint16_t addr, uint8_t* buf, uint16_t len) {
    uint16_t i;
    SPI0_CS_Low();
    SPI0_Transfer(CMD_READ);
    SPI0_Transfer((addr >> 8) & 0xFF);
    SPI0_Transfer(addr & 0xFF);
    for(i = 0; i < len; i++) {
        buf[i] = SPI0_Transfer(0xFF);
    }
    SPI0_CS_High();
}

void EEPROM_WriteBuffer(uint16_t addr, uint8_t* buf, uint16_t len) {
    uint16_t i;
    for(i = 0; i < len; i++) {
        EEPROM_WriteByte(addr + i, buf[i]);
    }
}
