//kpm.c
#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "delay.h"
#include "timer.h"
#include "kpm_defines.h"
#include "kpm.h"

u8 KPMLUT[4][4]= {{'1','2','3','A'},
				  {'4','5','6','B'},
				  {'7','8','9','C'},
				  {'*','0','#','D'}};

void Init_KPM(void)
{
	//cfg rows(p1.16-p1.19) as outputs
	WRITENIBBLE(IODIR1,ROW0,15);
}

u32 colscan(void)
{
	if(READNIBBLE(IOPIN1,COL0)<15)
		return 0;
	else
		return 1;
}

u32 rowcheck(void)
{
	u32 rno;
	for(rno=0;rno<4;rno++)
	{
		WRITENIBBLE(IOPIN1,ROW0,(~(1<<rno)&0x0F));
		if(colscan()==0)
			break;
	}
	//make rows as defaults
	IOCLR1=15<<ROW0;
	return rno;
}

u32 colcheck(void)
{
	u32 cno;
	for(cno=0;cno<4;cno++)
	{
		if(READBIT(IOPIN1,(cno+COL0))==0)
			break;
	}
	return cno;
}

//blocking read (waits for a key)
u32 keyscan(void)
{
	u32 rno,cno,key;
	//wait for switch press
	while(colscan());
	//find rno
	rno=rowcheck();
	//find cno
	cno=colcheck();
	//collect key using kpmLut
	key=KPMLUT[rno][cno];
	//wait for switch release
	while(!colscan());
	return key;
}

//non blocking read: returns 0 if no key is pressed
//keeps main loop free for SW1/SW2, EINT1 flag and timeouts
u8 KPM_GetKey(void)
{
	u32 rno,cno,t;
	u8 key;

	if(colscan())
		return 0;
	//debounce
	delay_ms(DEBOUNCE_MS);
	if(colscan())
		return 0;

	rno=rowcheck();
	cno=colcheck();
	if(rno>3 || cno>3)
		return 0;
	key=KPMLUT[rno][cno];

	//wait for release (max 2s so a stuck key cannot hang the system)
	t=millis();
	while(!colscan() && !TimeElapsed(t,2000));
	delay_ms(DEBOUNCE_MS);
	return key;
}