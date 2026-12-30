#ifndef LCD_H
#define LCD_H

#define RS (1<<24)
#define EN (1<<25)

#define LCD_DATA_MASK (0xFF<<16)

void LCD_Init(void);
void LCD_Cmd(unsigned char);
void LCD_Data(unsigned char);
void LCD_Print(char *);
void LCD_Clear(void);
void LCD_SetCursor(unsigned char row,unsigned char col);
void LCD_Load_Symbols(void);

#endif

