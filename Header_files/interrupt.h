//interrupt.h
#ifndef _INTERRUPT_H
#define _INTERRUPT_H
#include "types.h"
extern volatile u8 admin_request;
void Init_EINT1(void);
void EINT1_ISR(void) __irq;
#endif