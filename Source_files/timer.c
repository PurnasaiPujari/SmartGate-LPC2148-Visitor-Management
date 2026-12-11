//timer.c
#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "timer.h"

//Timer0 is a free running 1ms counter used for debounce,
//input timeout, admin lockout and admin session timeout
void Init_Timer0(void)
{
	T0TCR=0x02;
	T0PR=(PCLK/1000)-1;
	T0TCR=0x01;
}

u32 millis(void)
{
	return T0TC;
}

//unsigned subtraction keeps this correct across counter wrap
u8 TimeElapsed(u32 start,u32 ms)
{
	return ((T0TC-start)>=ms);
}