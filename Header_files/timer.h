//timer.h
#ifndef _TIMER_H
#define _TIMER_H
#include "types.h"
void Init_Timer0(void);
u32  millis(void);
u8   TimeElapsed(u32 start,u32 ms);
#endif