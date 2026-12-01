/* Program      : Generate square wave using an 8-bit DAC (8051 C)
 * Connections  : DAC data input on port P1.
 * Compiler     : Keil C51
 * Source       : Lab record, page 27 (a)
 */
#include <reg51.h>
#define DAC P1

void delay()                    /* delay for the square-wave half period */
{
    unsigned int i;             /* delay loop counter */
    for (i = 0; i < 5535; i++)  /* long delay: 5535 iterations */
        ;                       /* empty body: busy-wait */
}

void main()                     /* program entry point */
{
    DAC = 0x00;                 /* start with DAC output low */
    while (1)                   /* repeat forever */
    {
        while (1)               /* outer loop (redundant with the one above) */
        {
            DAC = 0xFF;         /* drive DAC output high */
            delay();            /* hold the high level */
            DAC = 0x00;         /* drive DAC output low */
            delay();            /* hold the low level */
        }
    }
}

/* Output: Repeating square wave between 00H and FFH at the DAC output. */
