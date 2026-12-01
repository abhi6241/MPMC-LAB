/* Program      : Get a byte of data from P1; if less than 100 send it to P2, else send it to P3 (8051 C)
 * Description  : Reads P1 and routes the value to P2 (<100) or P3.
 * Compiler     : Keil C51
 * Source       : Lab record, page 20
 */
#include <reg51.h>

void main()           /* program entry point */
{
    unsigned char x;  /* byte read from P1 */
    while (1)         /* repeat forever */
    {
        x = P1;       /* read input port */
        if (x < 100)  /* value below 100: route to P2 */
            P2 = x;   /* send value to P2 */
        else          /* value 100 or more: route to P3 */
            P3 = x;   /* send value to P3 */
    }
}

/* Output: Port 1 <- 0x07  =>  Port 2 <- 0x07
 *         Port 1 <- 0xFC  =>  Port 3 <- 0xFC */
