//rtc.h
#ifndef _RTC_H
#define _RTC_H
#include "types.h"
void RTC_Init(void);
void GetRTCTimeInfo(s32 *hr,s32 *mi,s32 *sec);
void GetRTCDateInfo(s32 *dd,s32 *mm,s32 *yyyy);
void SetRTCTimeInfo(u32 hr,u32 mi,u32 sec);
void SetRTCDateInfo(u32 dd,u32 mm,u32 yyyy);
void SetRTCDay(u32 day);
u8   IsLeapYear(u32 yyyy);
u32  DaysInMonth(u32 mm,u32 yyyy);
u8   IsValidDate(u32 dd,u32 mm,u32 yyyy);
u8   IsValidTime(u32 hh,u32 mm,u32 ss);
u32  RTC_GetEpochSec(void);
#endif