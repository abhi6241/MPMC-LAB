/* Program      : Control two LEDs using one switch (8051)
 * Description  : Switch at P1.0 selects opposite states on P2.0/P2.1.
 * Compiler     : Keil C51
 */
#include <reg51.h>

sbit sw   = P1^0;                                             /* switch input on P1.0 */
sbit LED1 = P2^0;                                             /* LED 1 on P2.0 */
sbit LED2 = P2^1;                                             /* LED 2 on P2.1 */

void delay(void)                                              /* fixed software delay */
{
    unsigned int i, j;                                        /* delay loop counters */
    for (i = 0; i < 200; i++)                                 /* outer delay loop */
        for (j = 0; j < 1275; j++)                            /* inner loop: ~1 ms at 12 MHz */
            ;                                                 /* empty body: busy-wait */
}

void main(void)                                               /* program entry point */
{
    sw = 1; /* Configure switch pin as input */
    while (1)                                                 /* repeat forever */
    {
        if (sw == 0)                                          /* switch pressed (active low) */
        {
            LED1 = 0; /* Switch pressed: LED1 on (active-low) */
            LED2 = 1; /* LED2 off */
        }
        else                                                  /* switch released */
        {
            LED1 = 1; /* LED1 off */
            LED2 = 0; /* LED2 on */
        }
        delay();                                              /* keep the output state stable briefly */
    }
}

/* Output: The two LEDs show complementary states based on the switch. */
