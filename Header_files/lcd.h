//lcd.h
#ifndef _LCD_H
#define _LCD_H
#include "types.h"
void WriteLCD(u8 byte);
void CmdLCD(u8 cmd);
void InitLCD(void);
void CharLCD(u8 asciiVal);
void StrLCD(s8 *str);
void U32LCD(u32 n);
void S32LCD(s32 n);
void F32LCD(f32 fn,u8 nDP);
void BuildCGRAM(u8 *p,u8 nBytes);
void U32PadLCD(u32 n,u8 width);
void TimeLCD(u32 hh,u32 mm,u32 ss);
void GotoLCD(u8 line,u8 pos);
void MsgLCD(s8 *line1,s8 *line2,u32 ms);
#endif
