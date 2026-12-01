/* Program      : Blink all LEDs connected to P1 (8051)
 * Description  : Alternates P1 between 00H and FFH.
 * Compiler     : Keil C51
 */
#include <reg51.h>

void delay(void)                              /* fixed software delay */
{
    unsigned int i, j;                        /* delay loop counters */
    for (i = 0; i < 200; i++)                 /* outer delay loop: 200 iterations */
        for (j = 0; j < 1275; j++)            /* inner loop: ~1 ms at 12 MHz */
            ;                                 /* empty body: busy-wait */
}

void main(void)                               /* program entry point */
{
    while (1)                                 /* repeat forever */
    {
        P1 = 0x00; /* Drive all pins low */
        delay();                              /* hold all-LEDs-on state */
        P1 = 0xFF; /* Drive all pins high */
        delay();                              /* hold all-LEDs-off state */
    }
}

/* Output: LEDs on P1 blink together; ON/OFF depends on wiring. */
