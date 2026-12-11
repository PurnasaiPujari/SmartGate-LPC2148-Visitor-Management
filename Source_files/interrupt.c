//interrupt.c
#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "interrupt.h"

//set by ISR, cleared by main loop
volatile u8 admin_request;
static volatile u32 last_press;

void Init_EINT1(void)
{
	admin_request=0;
	last_press=T0TC-EINT_DEBOUNCE_MS;

	//p0.3 as EINT1 (PINSEL0 bits 7:6 = 11)
	PINSEL0|=(3<<6);
	//edge sensitive, falling edge
	EXTMODE|=(1<<1);
	EXTPOLAR&=~(1<<1);
	//clear any pending flag
	EXTINT=(1<<1);

	//EINT1 = VIC channel 15, vectored slot 0, IRQ
	VICIntSelect&=~(1<<15);
	VICVectCntl0=(1<<5)|15;
	VICVectAddr0=(u32)EINT1_ISR;
	VICIntEnable=(1<<15);
}

//keep ISR short : only set flag, debounce using Timer0
void EINT1_ISR(void) __irq
{
	if((T0TC-last_press)>=EINT_DEBOUNCE_MS)
	{
		admin_request=1;
		last_press=T0TC;
	}
	EXTINT=(1<<1);		//clear EINT1 flag
	VICVectAddr=0;		//acknowledge VIC
}