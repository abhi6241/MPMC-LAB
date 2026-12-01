/* Program      : Interface LED to 8051 MC at P2.5 with some delay (8051 C)
 * Description  : Blinks a single LED on pin P2.5, ~0.5 s ON / 0.5 s OFF.
 * Compiler     : Keil C51
 * Source       : Lab record, page 23
 */
#include <reg51.h>

sbit led = P2^5;                    /* LED on P2.5 (active low) */

void delay(unsigned int t)          /* delay of t milliseconds */
{
    unsigned int i, j;              /* delay loop counters */
    for (i = 0; i < t; i++)         /* outer loop: t iterations */
    {
        for (j = 0; j < 1275; j++)  /* inner loop: ~1 ms at 12 MHz */
            ;                       /* empty body: busy-wait */
    }
}

void main()                         /* program entry point */
{
    while (1)                       /* repeat forever */
    {
        led = 0;                    /* LED on */
        delay(500);                 /* hold for ~500 ms */
        led = 1;                    /* LED off */
        delay(500);                 /* hold for ~500 ms */
    }
}

/* Output: LED on P2.5 blinks with ~0.5 s ON / 0.5 s OFF. */
