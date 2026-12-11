//gpio.c
#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "delay.h"
#include "timer.h"
#include "gpio.h"

void Init_Switches(void)
{
	//cfg SW1 (p0.18) and SW2 (p0.19) as gpio inputs (active low)
	IODIR0&=~((1<<SW_ENTRY)|(1<<SW_EXIT));
}

//returns 1 once per debounced press
u8 SwitchPressed(u8 pin)
{
	u32 t;
	if(READBIT(IOPIN0,pin)==0)
	{
		delay_ms(DEBOUNCE_MS);
		if(READBIT(IOPIN0,pin)==0)
		{
			//wait for release (max 2s)
			t=millis();
			while(READBIT(IOPIN0,pin)==0 && !TimeElapsed(t,2000));
			return 1;
		}
	}
	return 0;
}