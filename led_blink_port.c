/* Program      : Interface 8 LEDs at port 2 of 8051 MC with delay (8051 C)
 * Description  : Blinks all eight LEDs of port P2 together.
 * Compiler     : Keil C51
 * Source       : Lab record, page 23
 */
#include <reg51.h>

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
        P2 = 0xFF;                  /* all LEDs off (active-low wiring) */
        delay(500);                 /* hold for ~500 ms */
        P2 = 0x00;                  /* all LEDs on */
        delay(500);                 /* hold for ~500 ms */
    }
}

/* Output: All 8 LEDs on P2 blink together (~0.5 s each state). */
