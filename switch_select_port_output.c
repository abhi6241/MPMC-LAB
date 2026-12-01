/* Program      : Select output port using switch P1.5 (8051)
 * Description  : If P1.5 is high, output 55H on P0; otherwise AAH on P2.
 * Compiler     : Keil C51
 */
#include <reg51.h>

sbit mybit = P1^5;                              /* switch input on P1.5 */

void main(void)                                 /* program entry point */
{
    P1 = 0xFF; /* Release P1 pins for input */
    while (1)                                   /* repeat forever */
    {
        if (mybit == 1)                         /* switch high: select P0 */
            P0 = 0x55; /* Switch high */
        else                                    /* switch low: select P2 */
            P2 = 0xAA; /* Switch low */
    }
}

/* Output: P1.5 selects 55H on P0 or AAH on P2. */
