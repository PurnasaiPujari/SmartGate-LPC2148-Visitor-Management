//menu.c
#include <lpc214x.h>
#include "types.h"
#include "defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "kpm.h"
#include "delay.h"
#include "timer.h"
#include "rtc.h"
#include "uart.h"
#include "database.h"
#include "visitor.h"
#include "menu.h"

/* ReadInput() results */
#define IN_OK       0
#define IN_CANCEL   1
#define IN_EXIT     2
#define IN_TIMEOUT  3

/* Authenticate() results */
#define AUTH_OK       0
#define AUTH_LOCKED   1
#define AUTH_EXIT     2
#define AUTH_TIMEOUT  3

#define KEY_TIMEOUT 0xFF

static u8  failed_attempts=0;
static u8  locked=0;
static u32 lock_start=0;
static u32 session_t0=0;

/* waits for a key; returns KEY_TIMEOUT after 60s of inactivity */
static u8 AdminKey(void)
{
	u8 key;
	while(1)
	{
		key=KPM_GetKey();
		if(key)
		{
			session_t0=millis();
			return key;
		}
		if(TimeElapsed(session_t0,SESSION_TIMEOUT_MS))
			return KEY_TIMEOUT;
	}
}

/* line1 = title, line2 = input area with #=OK at column 12 */
static void DrawInputScreen(s8 *title)
{
	CmdLCD(CLEAR_LCD);
	StrLCD(title);
	GotoLCD(2,12);
	StrLCD("#=OK");
	GotoLCD(2,0);
}

/*
 * Reads digits on LCD line 2.
 * mask=1 shows '*' instead of digit (password)
 * starClears=1 : '*' clears typed digits, 0 : '*' cancels
 * '#' confirms, 'D' exits
 */
static u8 ReadInput(s8 *buf,u8 maxLen,u8 mask,u8 starClears,u8 *count)
{
	u8 key,n=0,i;
	*count=0;
	while(1)
	{
		key=AdminKey();
		if(key==KEY_TIMEOUT)
		{
			*count=n;
			return IN_TIMEOUT;
		}
		if(key>='0' && key<='9')
		{
			if(n<maxLen)
			{
				buf[n]=key;
				GotoLCD(2,n);
				CharLCD(mask?'*':key);
				n++;
			}
		}
		else if(key=='#')
		{
			*count=n;
			return IN_OK;
		}
		else if(key=='*')
		{
			if(starClears)
			{
				for(i=0;i<n;i++)
				{
					GotoLCD(2,i);
					CharLCD(' ');
				}
				n=0;
				GotoLCD(2,0);
			}
			else
			{
				*count=n;
				return IN_CANCEL;
			}
		}
		else if(key=='D')
		{
			*count=n;
			return IN_EXIT;
		}
	}
}

static u32 Num(s8 *b,u8 start,u8 len)
{
	u32 v=0;
	u8 i;
	for(i=0;i<len;i++)
		v=(v*10)+(b[start+i]-'0');
	return v;
}

static void LogRTC(s8 *label,u32 dd,u32 mm,u32 yyyy,u32 hh,u32 mi,u32 ss)
{
	UART0_Str(label);
	UART0_Date(dd,mm,yyyy);
	UART0_Tx(' ');
	UART0_Time(hh,mi,ss);
	UART0_NewLine();
}

static void SessionTimeout(void)
{
	MsgLCD("SESSION TIMEOUT","ADMIN CLOSED",1500);
	LogEvent("ADMIN SESSION TIMEOUT");
}

static void EditCancelled(void)
{
	MsgLCD("EDIT CANCELLED","RTC UNCHANGED",1500);
	LogEvent("RTC EDIT CANCELLED");
}

/* password prompt with 3 attempts, then 30s lockout (password is never logged) */
static u8 Authenticate(void)
{
	s8 pw[PASSWORD_MAX];
	u8 n,r,i,ok;

	while(1)
	{
		DrawInputScreen("ENTER PASSWORD");
		r=ReadInput(pw,PASSWORD_MAX,1,1,&n);

		if(r==IN_TIMEOUT)
		{
			for(i=0;i<PASSWORD_MAX;i++) pw[i]=0;
			return AUTH_TIMEOUT;
		}
		if(r!=IN_OK)
		{
			for(i=0;i<PASSWORD_MAX;i++) pw[i]=0;
			return AUTH_EXIT;
		}
		if(n==0)
			continue;

		ok=CheckPassword(pw,n);
		for(i=0;i<PASSWORD_MAX;i++) pw[i]=0;

		if(ok)
		{
			failed_attempts=0;
			return AUTH_OK;
		}

		failed_attempts++;
		MsgLCD("WRONG PASSWORD","ACCESS DENIED",1500);
		LogTimestamp();
		UART0_Str("AUTHENTICATION FAILED | ATTEMPT=");
		UART0_U32(failed_attempts);
		UART0_Tx('/');
		UART0_U32(MAX_FAILED);
		UART0_NewLine();

		if(failed_attempts>=MAX_FAILED)
		{
			locked=1;
			lock_start=millis();
			MsgLCD("ADMIN LOCKED","30 SEC",2000);
			LogEvent("ADMIN LOCKED 30 SEC");
			return AUTH_LOCKED;
		}
	}
}

static void EditDate(void)
{
	s8 buf[8];
	u8 n,r;
	u32 dd,mm,yyyy;
	s32 od,om,oy,hh,mi,ss;

	while(1)
	{
		DrawInputScreen("DATE DDMMYYYY");
		r=ReadInput(buf,8,0,0,&n);
		if(r==IN_TIMEOUT)
		{
			SessionTimeout();
			return;
		}
		if(r!=IN_OK)
		{
			EditCancelled();
			return;
		}
		if(n==8)
		{
			dd=Num(buf,0,2);
			mm=Num(buf,2,2);
			yyyy=Num(buf,4,4);
			if(IsValidDate(dd,mm,yyyy))
			{
				GetRTCDateInfo(&od,&om,&oy);
				GetRTCTimeInfo(&hh,&mi,&ss);
				LogRTC("RTC OLD: ",od,om,oy,hh,mi,ss);
				SetRTCDateInfo(dd,mm,yyyy);
				GetRTCTimeInfo(&hh,&mi,&ss);
				LogRTC("RTC NEW: ",dd,mm,yyyy,hh,mi,ss);
				MsgLCD("RTC UPDATED","DATE SAVED",1500);
				return;
			}
		}
		MsgLCD("INVALID DATE","RTC UNCHANGED",1500);
		LogEvent("RTC EDIT REJECTED | INVALID DATE");
	}
}

static void EditTime(void)
{
	s8 buf[6];
	u8 n,r;
	u32 hh,mi,ss;
	s32 dd,mm,yyyy,oh,om,os;

	while(1)
	{
		DrawInputScreen("SET TIME HHMMSS");
		r=ReadInput(buf,6,0,0,&n);
		if(r==IN_TIMEOUT)
		{
			SessionTimeout();
			return;
		}
		if(r!=IN_OK)
		{
			EditCancelled();
			return;
		}
		if(n==6)
		{
			hh=Num(buf,0,2);
			mi=Num(buf,2,2);
			ss=Num(buf,4,2);
			if(IsValidTime(hh,mi,ss))
			{
				GetRTCDateInfo(&dd,&mm,&yyyy);
				GetRTCTimeInfo(&oh,&om,&os);
				LogRTC("RTC OLD: ",dd,mm,yyyy,oh,om,os);
				SetRTCTimeInfo(hh,mi,ss);
				LogRTC("RTC NEW: ",dd,mm,yyyy,hh,mi,ss);
				MsgLCD("RTC UPDATED","TIME SAVED",1500);
				return;
			}
		}
		MsgLCD("INVALID TIME","RTC UNCHANGED",1500);
		LogEvent("RTC EDIT REJECTED | INVALID TIME");
	}
}

/* 1 = edit date, 2 = edit time, D = exit. Session closes after update/cancel. */
static void AdminMenu(void)
{
	u8 key;

	while(1)
	{
		MsgLCD("1.DATE  2.TIME","D=EXIT",0);
		key=AdminKey();

		if(key==KEY_TIMEOUT)
		{
			SessionTimeout();
			return;
		}
		if(key=='D')
			return;

		if(key=='1' || key=='2')
		{
			//RTC edits allowed only when nobody is inside
			if(occupancy!=0)
			{
				MsgLCD("RTC EDIT DENIED","VISITORS INSIDE",1500);
				LogEvent("RTC EDIT REJECTED | VISITORS INSIDE");
				continue;
			}
			if(key=='1')
				EditDate();
			else
				EditTime();
			return;
		}
	}
}

/* called from main loop when EINT1 request flag is set */
void AdminSession(void)
{
	u8 r;
	u32 remaining;

	LogEvent("EINT1 ADMIN REQUEST");

	if(locked)
	{
		if(TimeElapsed(lock_start,LOCKOUT_MS))
		{
			locked=0;
			failed_attempts=0;
		}
		else
		{
			remaining=((LOCKOUT_MS-(millis()-lock_start))+999)/1000;
			CmdLCD(CLEAR_LCD);
			StrLCD("ADMIN LOCKED");
			GotoLCD(2,0);
			StrLCD("WAIT ");
			U32LCD(remaining);
			StrLCD(" SEC");
			delay_ms(2000);
			LogEvent("ADMIN REQUEST DENIED | LOCKED");
			return;
		}
	}

	session_t0=millis();
	r=Authenticate();

	if(r==AUTH_OK)
	{
		LogEvent("AUTHENTICATION SUCCESS");
		MsgLCD("ACCESS GRANTED","ADMIN MODE",1000);
		AdminMenu();
	}
	else if(r==AUTH_TIMEOUT)
	{
		SessionTimeout();
	}

	LogEvent("ADMIN SESSION CLOSED");
	CmdLCD(CLEAR_LCD);
}
