#include <lpc214x.h>
#include "keypad.h"
#include "delay.h"

void Keypad_Init(void) {
    IODIR1 |= (0x0F << 16);
    IODIR1 &= ~(0x0F << 20);
}

char Keypad_GetKey(void) {
    int r, c;
    uint32_t cols;
    char keys[4][4] = {
        {'1', '2', '3', 'A'},
        {'4', '5', '6', 'B'},
        {'7', '8', '9', 'C'},
        {'*', '0', '#', 'D'}
    };
    
    for (r = 0; r < 4; r++) {
        IOSET1 = (0x0F << 16);
        IOCLR1 = (1 << (16 + r));
        delay_us(10);
        
        cols = (IOPIN1 >> 20) & 0x0F;
        if (cols != 0x0F) {
            for (c = 0; c < 4; c++) {
                if (!(cols & (1 << c))) {
                    while (!((IOPIN1 >> 20) & (1 << c)));
                    return keys[r][c];
                }
            }
        }
    }
    return 0;
}
