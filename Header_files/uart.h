//uart.h
#ifndef _UART_H
#define _UART_H
#include "types.h"
void InitUART0(void);
void UART0_Tx(u8 ch);
void UART0_Str(s8 *str);
void UART0_NewLine(void);
void UART0_U32(u32 n);
void UART0_U32Pad(u32 n,u8 width);
void UART0_Time(u32 hh,u32 mm,u32 ss);
void UART0_Date(u32 dd,u32 mm,u32 yyyy);
void LogTimestamp(void);
void LogEvent(s8 *msg);
#endif