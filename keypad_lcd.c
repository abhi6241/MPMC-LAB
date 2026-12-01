/* Program      : Interface 16x2 LCD and keypad with 8051 MC (8051 C)
 * Description  : Rows R1-R4 on P1.0-P1.3, columns C1-C3 on
 *                P1.4-P1.6; LCD data bus on 0xA0 (P2), rs/rw/en on
 *                P3.7/P3.6/P3.5. Prints "Key Test:" and shows the
 *                pressed key on the second line.
 * Compiler     : Keil C51 (at89x52.h)
 * Source       : Lab record, pages 28-29
 */
#include <at89x52.h>

sbit R1 = P1^0;                             /* keypad row 1 on P1.0 */
sbit R2 = P1^1;                             /* keypad row 2 on P1.1 */
sbit R3 = P1^2;                             /* keypad row 3 on P1.2 */
sbit R4 = P1^3;                             /* keypad row 4 on P1.3 */
sbit C1 = P1^4;                             /* keypad column 1 on P1.4 */
sbit C2 = P1^5;                             /* keypad column 2 on P1.5 */
sbit C3 = P1^6;                             /* keypad column 3 on P1.6 */
sfr ldata = 0xA0;                           /* LCD data bus mapped to port 2 (address A0H) */
sbit rs = P3^7;                             /* LCD register select on P3.7 */
sbit rw = P3^6;                             /* LCD read/write on P3.6 */
sbit en = P3^5;                             /* LCD enable on P3.5 */

void delay(int t)                           /* delay of t milliseconds */
{
    int i, j;                               /* delay loop counters */
    for (i = 0; i < t; i++)                 /* outer delay loop */
        for (j = 0; j < 1275; j++)          /* inner loop: ~1 ms at 12 MHz */
            ;                               /* empty body: busy-wait */
}

void lcd_cmd(char c)                                          /* send a command byte to the LCD */
{
    ldata = c;                              /* put command byte on LCD data bus */
    rs = 0;                                 /* select command register */
    rw = 0;                                 /* write operation */
    en = 1; delay(1);                       /* pulse enable high and hold briefly */
    en = 0;                                 /* falling edge latches the command */
}

void lcd_data(char c)                                         /* send a data byte to the LCD */
{
    ldata = c; rs = 1;                      /* put data byte on bus, select data register */
    rw = 0;                                 /* write operation */
    en = 1; delay(1);                       /* pulse enable high and hold briefly */
    en = 0;                                 /* falling edge latches the data */
}

char keyscan()                                                /* scan the 4x3 keypad and return the pressed key */
{
    R1 = R2 = R3 = R4 = 0;                  /* drive all rows low to detect any key */
    C1 = C2 = C3 = 1;                       /* release columns as inputs */
    while (1)                               /* repeat forever */
    {
        if (C1 == 0 || C2 == 0 || C3 == 0)  /* a column pulled low means a key is pressed */
        {
            /* ROW1 */
            R1 = 0;                         /* select row 1 */
            R2 = R3 = R4 = 1;               /* keep other rows high */
            if (C1 == 0)                    /* row 1, column 1 */
                return 1;                   /* key '1' */
            if (C2 == 0)                    /* row 1, column 2 */
                return 2;                   /* key '2' */
            if (C3 == 0)                    /* row 1, column 3 */
                return 3;                   /* key '3' */
            /* ROW2 */
            R2 = 0; R1 = R3 = R4 = 1;       /* select row 2 (other rows high) */
            if (C1 == 0)                    /* row 2, column 1 */
                return 4;                   /* key '4' */
            if (C2 == 0)                    /* row 2, column 2 */
                return 5;                   /* key '5' */
            if (C3 == 0)                    /* row 2, column 3 */
                return 6;                   /* key '6' */
            /* ROW3 */
            R3 = 0; R1 = R2 = R4 = 1;       /* select row 3 (other rows high) */
            if (C1 == 0)                    /* row 3, column 1 */
                return 7;                   /* key '7' */
            if (C2 == 0)                    /* row 3, column 2 */
                return 8;                   /* key '8' */
            if (C3 == 0)                    /* row 3, column 3 */
                return 9;                   /* key '9' */
            /* ROW4 */
            R4 = 0; R1 = R2 = R3 = 1;       /* select row 4 (other rows high) */
            if (C1 == 0)                    /* row 4, column 1 */
                return '*';                 /* key '*' */
            if (C2 == 0)                    /* row 4, column 2 */
                return 0;                   /* key '0' */
            if (C3 == 0)                    /* row 4, column 3 */
                return '#';                 /* key '#' */
        }
    }
}

void lcd_print(char *s)                                       /* send a NUL-terminated string to the LCD */
{
    while (*s)                              /* send characters until end of string */
    {
        lcd_data(*s);                       /* display current character */
        s++;                                /* advance to the next character */
    }
}

void lcdinit(void)                                            /* initialise the LCD in 8-bit, 2-line mode */
{
    lcd_cmd(0x38);                          /* 8-bit mode, 2 lines */
    lcd_cmd(0x0E);                          /* display on, cursor on */
    lcd_cmd(0x01);                          /* clear display */
    lcd_cmd(0x06);                          /* auto-increment cursor */
}

void main()                                 /* program entry point */
{
    lcdinit();                              /* initialise the LCD */
    lcd_cmd(0x80);                          /* cursor to start of line 1 */
    lcd_print("Key Test:");                 /* heading on line 1 */
    lcd_cmd(0xC0);                          /* cursor to start of line 2 */
    while (1)                               /* repeat forever */
    {
        int key;                            /* pressed key */
        key = keyscan();                    /* poll the keypad */
        if (key >= 0 && key <= 9)           /* numeric key 0..9 */
        {
            lcd_data(key + '0');            /* convert digit to ASCII and display */
        }
        else                                /* * or # key */
        {
            lcd_data(key);                  /* display the symbol as-is */
        }
        delay(100);                         /* short debounce delay */
    }
}

/* Output: LCD shows "Key Test:" on line 1; the pressed keypad key
 * (1-9, *, 0, #) appears on line 2. */
