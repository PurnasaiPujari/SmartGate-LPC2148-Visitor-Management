//delay.h
#ifndef _DELAY_H
#define _DELAY_H
#include "types.h"
void InitDelay(void);
void delay_us(u32 us);
void delay_ms(u32 ms);
void delay_s(u32 s);
#endif