/* Program      : Transfer message 'YES' serially at 9600 baud, 8-bit data, 1 stop bit (8051 C)
 * Description  : Timer 1 mode 2 at TH1 = 0xFD sets the 9600 baud rate;
 *                ser_Tx() sends one character and clears TI.
 * Compiler     : Keil C51
 * Source       : Lab record, page 22
 */
#include <reg51.h>

void ser_Tx(unsigned char c)  /* transmit one character over UART */
{
    SBUF = c;                 /* write character to the serial buffer */
    while (TI == 0)           /* wait for transmission to finish */
        ;                     /* empty body: busy-wait */
    TI = 0;                   /* clear TI for the next character */
}

void main()                   /* program entry point */
{
    TMOD = 0x20;              /* Timer 1, mode 2 for the baud clock */
    TH1 = 0xFD;               /* reload value for 9600 baud */
    SCON = 0x50;              /* 8-bit UART, receive enabled */
    TR1 = 1;                  /* start the baud-rate timer */
    while (1)                 /* repeat forever */
    {
        ser_Tx('Y');          /* send 'Y' */
        ser_Tx('E');          /* send 'E' */
        ser_Tx('S');          /* send 'S' */
        ser_Tx(' ');          /* send a separating space */
    }
}

/* Output: Serial window (UART): YES YES YES .... continuously. */
