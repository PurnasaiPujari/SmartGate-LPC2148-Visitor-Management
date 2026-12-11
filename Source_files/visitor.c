//visitor.c
#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"
#include "timer.h"
#include "rtc.h"
#include "uart.h"
#include "database.h"
#include "visitor.h"

#define ST_IDLE      0
#define ST_INPUT     1
#define ST_SELECTED  2

VISITOR visitor[MAX_VISITORS];
u32 occupancy;

static u8  state;
static u8  id_len;
static s8  id_buf[ID_DIGITS];
static s32 sel_index;
static u32 sel_id;
static u32 last_input;
static u8  home_drawn;

void InitVisitors(void)
{
	u32 i;
	for(i=0;i<MAX_VISITORS;i++)
	{
		visitor[i].inside=0;
		visitor[i].entry_sec=0;
	}
	occupancy=0;
	state=ST_IDLE;
	id_len=0;
	sel_index=-1;
	home_drawn=0;
}

//force home screen to be redrawn
void ResetHomeScreen(void)
{
	home_drawn=0;
}

//clear selected ID after every transaction / cancel
void VisitorCancelInput(void)
{
	state=ST_IDLE;
	id_len=0;
	sel_index=-1;
	home_drawn=0;
}

//normal screen: TIME:hh:mm:ss / VISITORS IN: 00
void DisplayStatus(void)
{
	static s32 last_sec=-1;
	static u32 last_occ=0xFFFF;
	s32 hh,mm,ss;

	if(state!=ST_IDLE)
		return;

	if(home_drawn==0)
	{
		CmdLCD(CLEAR_LCD);
		StrLCD("TIME:");
		GotoLCD(2,0);
		StrLCD("VISITORS IN: ");
		home_drawn=1;
		last_sec=-1;
		last_occ=0xFFFF;
	}

	GetRTCTimeInfo(&hh,&mm,&ss);
	if(ss!=last_sec)
	{
		GotoLCD(1,5);
		TimeLCD(hh,mm,ss);
		last_sec=ss;
	}
	if(occupancy!=last_occ)
	{
		GotoLCD(2,13);
		U32PadLCD(occupancy,2);
		last_occ=occupancy;
	}
}

static void LogID(u32 id)
{
	LogTimestamp();
	UART0_Str("ID=");
	UART0_U32Pad(id,4);
}

static void DrawIDScreen(void)
{
	CmdLCD(CLEAR_LCD);
	StrLCD("ENTER VISITOR ID");
	GotoLCD(2,12);
	StrLCD("#=OK");
	GotoLCD(2,0);
	state=ST_INPUT;
	id_len=0;
	sel_index=-1;
}

static void ValidateID(void)
{
	u32 id=0;
	u8 i;
	s32 idx;

	if(id_len!=ID_DIGITS)
	{
		MsgLCD("ENTER 4 DIGITS","ID INCOMPLETE",1000);
		VisitorCancelInput();
		return;
	}

	for(i=0;i<id_len;i++)
		id=(id*10)+(id_buf[i]-'0');

	idx=FindVisitorIndex(id);
	if(idx<0)
	{
		MsgLCD("INVALID ID","ACCESS DENIED",1500);
		LogID(id);
		UART0_Str(" UNAUTHORIZED");
		UART0_NewLine();
		VisitorCancelInput();
		return;
	}

	//authorized : wait for SW1 / SW2
	sel_index=idx;
	sel_id=id;
	state=ST_SELECTED;
	CmdLCD(CLEAR_LCD);
	StrLCD("ID:");
	U32PadLCD(id,4);
	StrLCD(" VALID");
	GotoLCD(2,0);
	StrLCD("SW1=IN  SW2=OUT");
	last_input=millis();
}

//keypad handling for visitor ID : 0-9 digits, # confirm, * clear/cancel
void VisitorKey(u8 key)
{
	if(key>='0' && key<='9')
	{
		if(state!=ST_INPUT)
			DrawIDScreen();
		if(id_len<ID_DIGITS)
		{
			id_buf[id_len]=key;
			GotoLCD(2,id_len);
			CharLCD(key);
			id_len++;
		}
		last_input=millis();
	}
	else if(key=='*')
	{
		if(state!=ST_IDLE)
			VisitorCancelInput();
	}
	else if(key=='#')
	{
		if(state==ST_INPUT)
			ValidateID();
	}
}

//drop unfinished ID entry / selection after inactivity
void VisitorTimeoutCheck(void)
{
	if(state!=ST_IDLE && TimeElapsed(last_input,INPUT_TIMEOUT_MS))
		VisitorCancelInput();
}

//SW1 : register entry
void VisitorEntry(void)
{
	if(state!=ST_SELECTED)
	{
		MsgLCD("SELECT ID FIRST","ENTER ID + #",1200);
		VisitorCancelInput();
		return;
	}

	CmdLCD(CLEAR_LCD);
	StrLCD("ID:");
	U32PadLCD(sel_id,4);

	if(visitor[sel_index].inside)
	{
		//duplicate entry
		StrLCD(" INSIDE");
		GotoLCD(2,0);
		StrLCD("DUPLICATE ENTRY");
		LogID(sel_id);
		UART0_Str(" DUPLICATE ENTRY REJECTED");
		UART0_NewLine();
	}
	else
	{
		visitor[sel_index].inside=1;
		visitor[sel_index].entry_sec=RTC_GetEpochSec();
		occupancy++;
		StrLCD(" ENTRY OK");
		GotoLCD(2,0);
		StrLCD("VISITORS IN: ");
		U32PadLCD(occupancy,2);
		LogID(sel_id);
		UART0_Str(" ENTRY | INSIDE=");
		UART0_U32Pad(occupancy,2);
		UART0_NewLine();
	}
	delay_ms(1500);
	VisitorCancelInput();
}

//SW2 : register exit
void VisitorExit(void)
{
	u32 now,dur;

	if(state!=ST_SELECTED)
	{
		MsgLCD("SELECT ID FIRST","ENTER ID + #",1200);
		VisitorCancelInput();
		return;
	}

	CmdLCD(CLEAR_LCD);
	StrLCD("ID:");
	U32PadLCD(sel_id,4);

	if(visitor[sel_index].inside==0)
	{
		//invalid exit
		StrLCD(" NOT IN");
		GotoLCD(2,0);
		StrLCD("EXIT REJECTED");
		LogID(sel_id);
		UART0_Str(" EXIT REJECTED | NOT INSIDE");
		UART0_NewLine();
	}
	else
	{
		now=RTC_GetEpochSec();
		dur=(now>=visitor[sel_index].entry_sec)?(now-visitor[sel_index].entry_sec):0;
		visitor[sel_index].inside=0;
		if(occupancy>0)
			occupancy--;

		StrLCD(" EXIT OK");
		GotoLCD(2,0);
		StrLCD("DUR ");
		TimeLCD(dur/3600,(dur%3600)/60,dur%60);

		LogID(sel_id);
		UART0_Str(" EXIT | DURATION=");
		UART0_Time(dur/3600,(dur%3600)/60,dur%60);
		UART0_Str(" | INSIDE=");
		UART0_U32Pad(occupancy,2);
		UART0_NewLine();
	}
	delay_ms(1500);
	VisitorCancelInput();
}