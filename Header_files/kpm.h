//kpm.h
#ifndef _KPM_H
#define _KPM_H
#include "types.h"
void Init_KPM(void);
u32  colscan(void);
u32  rowcheck(void);
u32  colcheck(void);
u32  keyscan(void);
u8   KPM_GetKey(void);
#endif