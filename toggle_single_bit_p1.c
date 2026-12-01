/* Program      : Toggle a single port bit (8051)
 * Description  : Continuously toggles P1.0 to blink an LED.
 * Compiler     : Keil C51
 */
#include <reg51.h>

sbit led = P1^0;                            /* LED on P1.0 */

void delay(void)                            /* fixed software delay */
{
    unsigned int i, j;                      /* delay loop counters */
    for (i = 0; i < 200; i++)                                 /* outer delay loop */
        for (j = 0; j < 1275; j++)          /* inner loop: ~1 ms at 12 MHz */
            ;                               /* outer delay loop */
}

void main(void)                             /* program entry point */
{
    while (1)                               /* repeat forever */
    {
        led = !led; /* Invert only P1.0 */
        delay();                            /* hold state before toggling again */
    }
}

/* Output: LED connected to P1.0 toggles continuously. */
