//defines.h
#ifndef _DEFINES_H
#define _DEFINES_H

#include "types.h"

/* System clock : 12MHz crystal, PLL x5 => CCLK 60MHz, PCLK = CCLK/4 = 15MHz */
#define FOSC 12000000
#define CCLK 60000000
#define PCLK 15000000

/* Bit / field access macros */
#define SETBIT(WORD,BITPOS)             WORD|=(1<<(BITPOS))
#define CLRBIT(WORD,BITPOS)             WORD&=~(1<<(BITPOS))
#define READBIT(WORD,BITPOS)            (((WORD)>>(BITPOS))&1)
#define READNIBBLE(WORD,BITPOS)         (((WORD)>>(BITPOS))&0xF)
#define WRITENIBBLE(WORD,BITPOS,NIBBLE) WORD=(((WORD)&~(0xF<<(BITPOS)))|((NIBBLE)<<(BITPOS)))
#define WRITEBYTE(WORD,BITPOS,BYTE)     WORD=(((WORD)&~(0xFF<<(BITPOS)))|((BYTE)<<(BITPOS)))

/* Switch pins (active low) */
#define SW_ENTRY 18   /* SW1 - P0.18        */
#define SW_EXIT  19   /* SW2 - P0.19        */
#define SW_ADMIN 3    /* SW3 - P0.3 / EINT1 */

/* Application settings */
#define MAX_VISITORS        10
#define ID_DIGITS           4
#define PASSWORD_MAX        8
#define MAX_FAILED          3
#define LOCKOUT_MS          30000    /* admin lockout after 3 failures */
#define SESSION_TIMEOUT_MS  60000    /* admin inactivity timeout       */
#define INPUT_TIMEOUT_MS    15000    /* visitor ID entry / selection   */
#define DEBOUNCE_MS         20
#define EINT_DEBOUNCE_MS    200
#define UART0_BAUD          9600

/* RTC options */
#define RTC_USE_CRYSTAL     1        /* 1 = 32.768kHz crystal, 0 = PCLK prescaler */
#define RTC_SET_DEFAULT     1        /* 1 = load default date/time at every boot  */
#define DEF_HH 9
#define DEF_MM 0
#define DEF_SS 0
#define DEF_DD 24
#define DEF_MO 11
#define DEF_YY 2026

#endif