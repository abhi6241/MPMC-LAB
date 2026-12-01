/* Program      : Display keypad key on seven-segment (8051)
 * Description  : Scans a 3x3 keypad and displays key 1-9.
 * Connections  : Rows P1.0-P1.2, columns P1.4-P1.6;
 *                common-cathode seven-segment data on P2.
 * Compiler     : Keil C51
 */
#include <reg51.h>

unsigned char code segment_code[10] = {                       /* segment patterns for digits 0..9 (common cathode) */
    0x3F, 0x06, 0x5B, 0x4F, 0x66,                             /* codes for digits 0..4 */
    0x6D, 0x7D, 0x07, 0x7F, 0x6F                              /* codes for digits 5..9 */
};                                                            /* end of segment lookup table */

unsigned char scan_key(void)                                  /* scan the 3x3 keypad: return key 1..9 or 0 */
{
    unsigned char row, col;                                   /* row index and column bits read from P1 */
    unsigned char code row_pattern[3] = {0xFE, 0xFD, 0xFB};   /* drive one row low at a time */
    for (row = 0; row < 3; row++)                             /* scan each of the three rows */
    {
        P1 = 0xFF;                                            /* release keypad pins before driving a row */
        P1 = row_pattern[row]; /* Drive selected row low */
        col = P1 & 0x70;        /* Read column pins */
        if (col != 0x70)                                      /* at least one key in this row is pressed */
        {
            if ((col & 0x10) == 0) return row * 3 + 1;        /* left column: key = row*3+1 */
            if ((col & 0x20) == 0) return row * 3 + 2;        /* middle column: key = row*3+2 */
            if ((col & 0x40) == 0) return row * 3 + 3;        /* right column: key = row*3+3 */
        }
    }
    return 0;                                                 /* no key pressed */
}

void delay(void)                                              /* fixed software delay */
{
    unsigned int i;                                           /* delay loop counter */
    for (i = 0; i < 2000; i++)                                /* short debounce delay */
        ;                                                     /* empty body: busy-wait */
}

void main(void)                                               /* program entry point */
{
    unsigned char key;                                        /* key returned by the scan */
    P1 = 0xFF;                                                /* initialise keypad port */
    while (1)                                                 /* repeat forever */
    {
        key = scan_key();                                     /* poll the keypad */
        if (key != 0)                                         /* update display only on a key press */
        {
            P2 = segment_code[key]; /* Display pressed digit */
            delay();                                          /* brief delay after updating the display */
            while (scan_key() != 0)                           /* wait for key release before accepting another press */
                ; /* Wait for key release */
        }
    }
}

/* Output: Pressing keys 1-9 displays the matching digit.
 * Confirm row/column wiring and display polarity before use. */
