#ifndef RFID_H
#define RFID_H

#include <stdint.h>

void RFID_Init(void);
int RFID_ReadCard(char* buffer);
int RFID_Read_Extracted(char* buffer); /* Missing Function Prototyped */

#endif
