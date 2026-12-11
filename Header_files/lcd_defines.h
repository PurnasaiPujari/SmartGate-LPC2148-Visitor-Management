//lcd_defines.h
#ifndef _LCD_DEFINES_H
#define _LCD_DEFINES_H

//pin connections (RW is wired to GND, P0.18 is used by SW1)
#define LCD_DATA 8	//p0.8-p0.15
#define LCD_RS   16	//p0.16
#define LCD_EN   17	//p0.17

//LCD commands
#define CLEAR_LCD         0x01
#define RET_CUR_HOME      0x02
#define SHIFT_CUR_RIGHT   0x06
#define DSP_OFF           0x08
#define DSP_ON_CUR_OFF    0x0C
#define DSP_ON_CUR_ON     0x0E
#define DSP_ON_CUR_BLINK  0x0F
#define MODE_8BIT_1LINE   0x30
#define MODE_8BIT_2LINE   0x38
#define GOTO_LINE1_POS0   0x80
#define GOTO_LINE2_POS0   0xC0
#define GOTO_CGRAM_START  0x40

#endif