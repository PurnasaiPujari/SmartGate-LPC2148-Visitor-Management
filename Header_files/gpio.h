//gpio.h
#ifndef _GPIO_H
#define _GPIO_H
#include "types.h"
void Init_Switches(void);
u8   SwitchPressed(u8 pin);
#endif