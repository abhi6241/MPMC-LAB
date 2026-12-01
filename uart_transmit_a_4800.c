/* Program      : Transfer letter 'A' serially at 4800 baud, 8-bit data, 1 stop bit (8051 C)
 * Description  : Timer 1 mode 2 at TH1 = 0xFA sets the 4800 baud rate;
 *                SCON = 0x50 selects 8-bit UART, REN enabled.
 * Compiler     : Keil C51
 * Source       : Lab record, page 21
 */
#include <reg51.h>

void main()              /* initialise UART and send A repeatedly */
{
    TMOD = 0x20;         /* Timer 1, mode 2 for the baud clock */
    TH1 = 0xFA;          /* reload value for 4800 baud */
    SCON = 0x50;         /* 8-bit UART, receive enabled */
    TR1 = 1;             /* start the baud-rate timer */
    while (1)            /* repeat forever */
    {
        SBUF = 'A';      /* write A into the serial buffer */
        while (TI == 0)  /* wait for transmission to finish */
            ;            /* empty body: busy-wait */
        TI = 0;          /* clear TI for the next character */
    }
}

/* Output: Serial window (UART): AAAA .... continuously. */
