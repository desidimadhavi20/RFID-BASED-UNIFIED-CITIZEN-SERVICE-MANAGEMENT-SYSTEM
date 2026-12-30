#include <lpc214x.h>
#include "lcd.h"
#include "delay.h"


void LCD_Pulse(void)
{
    IOSET0 = EN;
    delay_us(10);
    IOCLR0 = EN;
    delay_ms(2);
}


void LCD_Send(unsigned char val)
{
    IOCLR0 = LCD_DATA_MASK;

    // send complete 8 bits
    IOSET0 = ((unsigned int)val << 16);

    LCD_Pulse();
}


void LCD_Cmd(unsigned char cmd)
{
    IOCLR0 = RS;

    LCD_Send(cmd);

    delay_ms(2);
}


void LCD_Data(unsigned char data)
{
    IOSET0 = RS;

    LCD_Send(data);

    delay_us(50);
}


void LCD_Init(void)
{
    IODIR0 |= LCD_DATA_MASK | RS | EN;


    delay_ms(100);


    IOCLR0 = RS;


    // 8 bit initialization
    LCD_Cmd(0x38);   // 8-bit, 2 line, 5x8 font

    LCD_Cmd(0x0C);   // display ON cursor OFF

    LCD_Cmd(0x06);   // increment cursor

    LCD_Cmd(0x01);   // clear display

    delay_ms(10);
}


void LCD_Print(char *str)
{
    while(*str)
    {
        LCD_Data(*str++);
    }
}


void LCD_Clear(void)
{
    LCD_Cmd(0x01);
    delay_ms(5);
}


void LCD_SetCursor(unsigned char row,unsigned char col)
{
    unsigned char addr;

    if(row==0)
        addr = 0x80 + col;
    else
        addr = 0xC0 + col;

    LCD_Cmd(addr);
}


void LCD_Load_Symbols(void)
{
    unsigned char i,j;

    unsigned char symbols[4][8]=
    {
        {0x04,0x0E,0x0E,0x04,0x04,0x1F,0x04,0x04},
        {0x00,0x0E,0x15,0x17,0x11,0x0E,0x00,0x00},
        {0x12,0x09,0x0E,0x1F,0x0E,0x09,0x12,0x00},
        {0x12,0x12,0x12,0x12,0x1F,0x0E,0x04,0x00}
    };


    LCD_Cmd(0x40);


    for(i=0;i<4;i++)
    {
        for(j=0;j<8;j++)
        {
            LCD_Data(symbols[i][j]);
        }
    }
}
