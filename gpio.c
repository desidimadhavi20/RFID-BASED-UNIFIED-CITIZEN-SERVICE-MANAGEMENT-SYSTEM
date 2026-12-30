#include <lpc214x.h>
#include "gpio.h"

void GPIO_Init(void) {
    IODIR0 |= LED_GREEN | LED_RED | BUZZER;
    IOCLR0 = LED_GREEN | LED_RED | BUZZER;
}

void LED_Green_On(void) { IOSET0 = LED_GREEN; }
void LED_Green_Off(void) { IOCLR0 = LED_GREEN; }
void LED_Red_On(void) { IOSET0 = LED_RED; }
void LED_Red_Off(void) { IOCLR0 = LED_RED; }
void Buzzer_On(void) { IOSET0 = BUZZER; }
void Buzzer_Off(void) { IOCLR0 = BUZZER; }

void Buzzer_Beep(uint32_t ms) {
    volatile uint32_t i;
    Buzzer_On();
    for(i = 0; i < ms * 1000; i++); 
    Buzzer_Off();
}
