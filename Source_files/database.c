//database.c
#include "types.h"
#include "defines.h"
#include "database.h"

//read-only constants : placed in Flash program memory
const u32 authorized_id[MAX_VISITORS]=
{
	1001,1002,1003,1004,1005,
	1006,1007,1008,1009,1010
};

//demo password only (laboratory use)
static const s8 admin_password[]="2580";

//returns index of ID in database, -1 if unauthorized
s32 FindVisitorIndex(u32 id)
{
	s32 i;
	for(i=0;i<MAX_VISITORS;i++)
	{
		if(authorized_id[i]==id)
			return i;
	}
	return -1;
}

//returns 1 if entered digits match the stored password
u8 CheckPassword(s8 *entered,u8 len)
{
	u8 i,plen=0,diff;
	while(admin_password[plen])
		plen++;
	diff=(len!=plen);
	for(i=0;i<len && i<plen;i++)
		diff|=(entered[i]!=admin_password[i]);
	return (diff==0);
}