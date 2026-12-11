//clock.c
#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "clock.h"

void InitPLL(void)
{
	//skip if Startup.s has already connected the PLL
	if(PLL0STAT&(1<<9))
		return;

	//M=5 (MSEL=4), P=2 (PSEL=1) => CCLK=60MHz, FCCO=240MHz
	PLL0CFG=0x24;
	PLL0CON=0x01;
	PLL0FEED=0xAA;
	PLL0FEED=0x55;

	//wait for PLL lock
	while(!(PLL0STAT&(1<<10)));

	//connect PLL
	PLL0CON=0x03;
	PLL0FEED=0xAA;
	PLL0FEED=0x55;

	//flash accelerator for 60MHz
	MAMCR=0x00;
	MAMTIM=0x04;
	MAMCR=0x02;

	//PCLK = CCLK/4 = 15MHz
	VPBDIV=0x00;
}