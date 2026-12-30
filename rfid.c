#include "uart.h"
#include "rfid.h"

void RFID_Init(void) {
    UART0_Init(9600);
}

int RFID_ReadCard(char* buffer) {
    int count = 0;
    if (UART0_Available()) {
        while (count < 12) {
            buffer[count++] = UART0_Read();
        }
        buffer[count] = '\0';
        return 1;
    }
    return 0;
}

/* Implementation of RFID_Read_Extracted */
int RFID_Read_Extracted(char* buffer) {
    int i;
    if (UART0_Available()) {
        if (UART0_Read() == 0x02) { /* Wait for Start byte */
            for(i = 0; i < 8; i++) {
                buffer[i] = UART0_Read();
            }
            buffer[8] = '\0';
            while(UART0_Read() != 0x03); /* Wait for End byte */
            return 1;
        }
    }
    return 0;
}
