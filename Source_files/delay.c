//delay.c
#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "delay.h"

//Timer1 is used only for blocking delays (1us tick)
void InitDelay(void)
{
	T1TCR=0x02;
	T1PR=(PCLK/1000000)-1;
	T1TCR=0x00;
}

void delay_us(u32 us)
{
	T1TCR=0x02;		//reset
	T1TCR=0x01;		//start
	while(T1TC<us);
	T1TCR=0x00;		//stop
}

void delay_ms(u32 ms)
{
	delay_us(ms*1000);
}

void delay_s(u32 s)
{
	while(s--)
		delay_ms(1000);
}