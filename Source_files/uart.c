//uart.c
#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "rtc.h"
#include "uart.h"

void InitUART0(void)
{
	u32 dl=(PCLK+(8*UART0_BAUD))/(16*UART0_BAUD);
	//p0.0 = TXD0, p0.1 = RXD0
	PINSEL0=(PINSEL0&~0x0F)|0x05;
	U0LCR=0x83;				//8N1, DLAB=1
	U0DLL=dl&0xFF;
	U0DLM=(dl>>8)&0xFF;
	U0LCR=0x03;				//DLAB=0
}

void UART0_Tx(u8 ch)
{
	while(!(U0LSR&0x20));
	U0THR=ch;
}

void UART0_Str(s8 *str)
{
	while(*str)
		UART0_Tx(*str++);
}

void UART0_NewLine(void)
{
	UART0_Tx('\r');
	UART0_Tx('\n');
}

void UART0_U32(u32 n)
{
	UART0_U32Pad(n,1);
}

void UART0_U32Pad(u32 n,u8 width)
{
	u8 a[10];
	s32 i=0;
	do
	{
		a[i]=(n%10)+48;
		n/=10;
		i++;
	}while(n>0 && i<10);
	while(i<width && i<10)
	{
		a[i]='0';
		i++;
	}
	for(--i;i>=0;i--)
		UART0_Tx(a[i]);
}

void UART0_Time(u32 hh,u32 mm,u32 ss)
{
	UART0_U32Pad(hh,2);
	UART0_Tx(':');
	UART0_U32Pad(mm,2);
	UART0_Tx(':');
	UART0_U32Pad(ss,2);
}

void UART0_Date(u32 dd,u32 mm,u32 yyyy)
{
	UART0_U32Pad(dd,2);
	UART0_Tx('/');
	UART0_U32Pad(mm,2);
	UART0_Tx('/');
	UART0_U32Pad(yyyy,4);
}

//prints "HH:MM:SS " from the RTC
void LogTimestamp(void)
{
	s32 hh,mm,ss;
	GetRTCTimeInfo(&hh,&mm,&ss);
	UART0_Time(hh,mm,ss);
	UART0_Tx(' ');
}

//timestamp + message + CRLF
void LogEvent(s8 *msg)
{
	LogTimestamp();
	UART0_Str(msg);
	UART0_NewLine();
}