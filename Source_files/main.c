/*
 * Project : SmartGate - Authorized Visitor Management System
 *           with Password-Protected RTC Configuration
 * File    : main.c
 * MCU     : LPC2148 (ARM7)
 *
 * Description:
 * Main application file responsible for system initialization,
 * visitor ID entry, entry/exit registration through SW1/SW2,
 * administrator request handling through EINT1 (SW3) and
 * timestamped logging on UART0.
 */

#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "clock.h"
#include "delay.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "kpm.h"
#include "gpio.h"
#include "rtc.h"
#include "timer.h"
#include "interrupt.h"
#include "uart.h"
#include "database.h"
#include "visitor.h"
#include "menu.h"

int main(void)
{
	u8 key;
	s32 dd,mo,yy,hh,mm,ss;

	/* Clock and delay time base (needed before the LCD can be used) */
	InitPLL();
	InitDelay();

	/* Initialize LCD first for debugging, then the remaining peripherals */
	InitLCD();
	Init_Switches();
	Init_KPM();
	RTC_Init();
	Init_Timer0();
	Init_EINT1();
	InitUART0();

#if RTC_SET_DEFAULT
	/* Set initial RTC date and time */
	SetRTCDateInfo(DEF_DD,DEF_MO,DEF_YY);
	SetRTCTimeInfo(DEF_HH,DEF_MM,DEF_SS);
#endif

	InitVisitors();

	/* System ready message on LCD and UART0 */
	MsgLCD("SMARTGATE","READY",1000);
	GetRTCDateInfo(&dd,&mo,&yy);
	GetRTCTimeInfo(&hh,&mm,&ss);
	UART0_Str("SMARTGATE READY | ");
	UART0_Date(dd,mo,yy);
	UART0_Tx(' ');
	UART0_Time(hh,mm,ss);
	UART0_NewLine();

	while(1)
	{
		/*
		 * EINT1 ISR only sets admin_request.
		 * Pending visitor input is cancelled and the
		 * administrator password prompt is opened here.
		 */
		if(admin_request)
		{
			admin_request=0;
			VisitorCancelInput();
			AdminSession();
			admin_request=0;		/* drop presses made during the session */
			ResetHomeScreen();
		}

		/* Keypad : visitor ID entry */
		key=KPM_GetKey();
		if(key)
			VisitorKey(key);

		/* SW1 : entry , SW2 : exit */
		if(SwitchPressed(SW_ENTRY))
			VisitorEntry();
		if(SwitchPressed(SW_EXIT))
			VisitorExit();

		VisitorTimeoutCheck();
		DisplayStatus();
	}
}