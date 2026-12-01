/* Program      : Generate 5 kHz square wave on P2 using Timer 0, Mode 1 (8051 C)
 * Description  : XTAL = 11.0592 MHz. T0M1_delay() loads Timer 0 mode 1
 *                with FFEAH (TL0=1AH, TH0=FFH) and waits for overflow.
 * Compiler     : Keil C51
 * Source       : Lab record, page 20
 */
#include <reg51.h>

void T0M1_delay()      /* generate one half period using Timer 0 mode 1 */
{
    TMOD = 0x01;       /* Timer 0, mode 1 (16-bit) */
    TL0 = 0x1A;        /* low byte of FFEAH count */
    TH0 = 0xFF;        /* high byte of FFEAH count */
    TR0 = 1;           /* start Timer 0 */
    while (TF0 == 0)   /* wait for Timer 0 overflow */
        ;              /* empty body: busy-wait */
    TR0 = 0;           /* stop Timer 0 */
    TF0 = 0;           /* clear overflow flag for next half period */
}

void main()            /* program entry point */
{
    while (1)          /* repeat forever */
    {
        P2 = 0xFF;     /* square wave high */
        T0M1_delay();  /* wait one half period */
        P2 = 0x00;     /* square wave low */
        T0M1_delay();  /* wait one half period */
    }
}

/* Output: Square wave on P2; half period measured in the record as
 * 0.268 ms (record notes it as ~ 0.25 ms). */
