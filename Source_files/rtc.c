//rtc.c
#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "rtc.h"

static const u8 dim[12]={31,28,31,30,31,30,31,31,30,31,30,31};

void RTC_Init(void)
{
	CCR=0x00;
#if RTC_USE_CRYSTAL
	//CLKSRC=1 : run from 32.768kHz crystal, prescaler bypassed
	CCR=0x11;
#else
	//prescaler from PCLK=15MHz
	PREINT=(PCLK/32768)-1;
	PREFRAC=PCLK-((PREINT+1)*32768);
	CCR=0x01;
#endif
}

u8 IsLeapYear(u32 yyyy)
{
	return ((yyyy%4==0 && yyyy%100!=0) || (yyyy%400==0));
}

u32 DaysInMonth(u32 mm,u32 yyyy)
{
	if(mm==2 && IsLeapYear(yyyy))
		return 29;
	return dim[mm-1];
}

u8 IsValidDate(u32 dd,u32 mm,u32 yyyy)
{
	if(yyyy<2000 || yyyy>2099)
		return 0;
	if(mm<1 || mm>12)
		return 0;
	if(dd<1 || dd>DaysInMonth(mm,yyyy))
		return 0;
	return 1;
}

u8 IsValidTime(u32 hh,u32 mm,u32 ss)
{
	return (hh<=23 && mm<=59 && ss<=59);
}

//days elapsed since 01/01/2000
static u32 DaysSince2000(u32 dd,u32 mm,u32 yyyy)
{
	u32 d=0,y,m;
	for(y=2000;y<yyyy;y++)
		d+=IsLeapYear(y)?366:365;
	for(m=1;m<mm;m++)
		d+=DaysInMonth(m,yyyy);
	d+=dd-1;
	return d;
}

void GetRTCTimeInfo(s32 *hr,s32 *mi,s32 *sec)
{
	u32 c0=CTIME0;
	*hr=(c0>>16)&0x1F;
	*mi=(c0>>8)&0x3F;
	*sec=c0&0x3F;
}

void GetRTCDateInfo(s32 *dd,s32 *mm,s32 *yyyy)
{
	u32 c1=CTIME1;
	*dd=c1&0x1F;
	*mm=(c1>>8)&0x0F;
	*yyyy=(c1>>16)&0xFFF;
}

void SetRTCTimeInfo(u32 hr,u32 mi,u32 sec)
{
	u32 c=CCR;
	CCR=c&~0x01;		//halt clock while loading
	HOUR=hr;
	MIN=mi;
	SEC=sec;
	CCR=c;
}

void SetRTCDateInfo(u32 dd,u32 mm,u32 yyyy)
{
	u32 c=CCR;
	CCR=c&~0x01;
	DOM=dd;
	MONTH=mm;
	YEAR=yyyy;
	//day of week (0=Sunday) ; 01/01/2000 was Saturday
	DOW=(DaysSince2000(dd,mm,yyyy)+6)%7;
	CCR=c;
}

void SetRTCDay(u32 day)
{
	DOW=day;
}

//seconds since 01/01/2000 00:00:00 (handles midnight / month / year rollover)
u32 RTC_GetEpochSec(void)
{
	u32 c0,c1,c0b;
	do
	{
		c0=CTIME0;
		c1=CTIME1;
		c0b=CTIME0;
	}while(c0!=c0b);

	return (DaysSince2000(c1&0x1F,(c1>>8)&0x0F,(c1>>16)&0xFFF)*86400)
			+(((c0>>16)&0x1F)*3600)
			+(((c0>>8)&0x3F)*60)
			+(c0&0x3F);
}