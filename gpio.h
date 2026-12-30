#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

// LED and Buzzer Pins
#define LED_GREEN (1 << 10)
#define LED_RED   (1 << 11)
#define BUZZER    (1 << 12)

void GPIO_Init(void);
void LED_Green_On(void);
void LED_Green_Off(void);
void LED_Red_On(void);
void LED_Red_Off(void);
void Buzzer_On(void);
void Buzzer_Off(void);
void Buzzer_Beep(uint32_t ms);

#endif
