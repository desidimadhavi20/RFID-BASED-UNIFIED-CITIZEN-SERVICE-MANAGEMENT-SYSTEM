#include "delay.h"

void delay_ms(uint32_t ms) {
    volatile uint32_t i;
    for(i = 0; i < ms * 2500; i++); 
}

void delay_us(uint32_t us) {
    volatile uint32_t i;
    for(i = 0; i < us * 3; i++);
}
