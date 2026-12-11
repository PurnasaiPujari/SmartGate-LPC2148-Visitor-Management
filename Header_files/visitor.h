//visitor.h
#ifndef _VISITOR_H
#define _VISITOR_H
#include "types.h"
#include "defines.h"

typedef struct
{
	u8  inside;
	u32 entry_sec;		//RTC seconds since 01/01/2000 at entry
}VISITOR;

extern VISITOR visitor[MAX_VISITORS];
extern u32 occupancy;

void InitVisitors(void);
void VisitorKey(u8 key);
void VisitorEntry(void);
void VisitorExit(void);
void VisitorCancelInput(void);
void VisitorTimeoutCheck(void);
void DisplayStatus(void);
void ResetHomeScreen(void);
#endif