//database.h
#ifndef _DATABASE_H
#define _DATABASE_H
#include "types.h"
#include "defines.h"
extern const u32 authorized_id[MAX_VISITORS];
s32 FindVisitorIndex(u32 id);
u8  CheckPassword(s8 *entered,u8 len);
#endif