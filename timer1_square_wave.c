/* Program      : Generate 2500 Hz frequency square wave on P2 using Timer 1, Mode 2 (8051 C)
 * Description  : T1M2_delay() loads Timer 1 mode 2 (auto-reload) with
 *                TH1 = -184 and waits for overflow.
 * Compiler     : Keil C51
 * Source       : Lab record, page 21
 */
#include <reg51.h>

void T1M2_delay()      /* generate one half period using Timer 1 mode 2 */
{
    TMOD = 0x20;       /* Timer 1, mode 2 (8-bit auto-reload) */
    TH1 = -184;        /* auto-reload value for 2500 Hz */
    TR1 = 1;           /* start Timer 1 */
    while (TF1 == 0)   /* wait for Timer 1 overflow */
        ;              /* empty body: busy-wait */
    TR1 = 0;           /* stop Timer 1 */
    TF1 = 0;           /* clear overflow flag for next half period */
}

void main()            /* program entry point */
{
    while (1)          /* repeat forever */
    {
        P2 = 0xFF;     /* square wave high */
        T1M2_delay();  /* wait one half period */
        P2 = 0x00;     /* square wave low */
        T1M2_delay();  /* wait one half period */
    }
}

/* Output: Square wave on P2; half period measured in the record as
 * 0.21 ms (record notes it as ~ 0.2 ms). */
