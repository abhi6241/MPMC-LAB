/* Program      : Toggle alternate bits of port P3 (8051)
 * Description  : Alternates 55H and AAH on port P3.
 * Compiler     : Keil C51
 */
#include <reg51.h>

void delay(void)                                          /* fixed software delay */
{
    unsigned int i;                                       /* delay loop counter */
    for (i = 0; i < 50000; i++)                           /* long software delay */
        ; /* Software delay */
}

void main(void)                                           /* program entry point */
{
    while (1)                                             /* repeat forever */
    {
        P3 = 0x55; /* Alternate bit pattern 01010101B */
        delay();                                          /* hold the first pattern */
        P3 = 0xAA; /* Complementary pattern 10101010B */
        delay();                                          /* hold the second pattern */
    }
}

/* Output: P3 alternates between 55H and AAH. */
