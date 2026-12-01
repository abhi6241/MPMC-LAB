/* Program      : Display required characters on 16x2 LCD display (8051 C)
 * Description  : HD44780-style LCD in 8-bit mode. Data bus on P2,
 *                RS on P0.0, EN on P0.1. Clears the screen and shows
 *                " ECE-B" forever.
 * Compiler     : Keil C51
 * Source       : Lab record, page 26
 */
#include <reg51.h>

#define LCD P2
sbit RS = P0^0;                                               /* LCD register select on P0.0 */
sbit EN = P0^1;                                               /* LCD enable on P0.1 */

void delay(unsigned int t)                                    /* delay of t milliseconds */
{
    unsigned int i, j;                                        /* delay loop counters */
    for (i = 0; i < t; i++) /* NOTE: record prints "j++" here */
    {
        for (j = 0; j < 1275; j++)                            /* inner loop: ~1 ms at 12 MHz */
            ;                                                 /* empty body: busy-wait */
    }
}

void cmd_lcd(unsigned char c)                                 /* send a command byte to the LCD */
{
    RS = 0;                                                   /* select command register */
    LCD = c;                                                  /* put command on the LCD bus */
    EN = 1; delay(2);                                         /* latch command with enable pulse */
    EN = 0;                                                   /* end enable pulse */
}

void write_LCD(unsigned char c)                               /* write a data byte to the LCD */
{
    EN = 1;                                                   /* start enable pulse */
    RS = 1;                                                   /* select data register */
    LCD = c; delay(2);                                        /* put data byte on bus and hold */
    EN = 0;                                                   /* latch the data byte */
}

void display(unsigned char *s)                                /* display a string on the LCD */
{
    while (*s)                                                /* send each character of the string */
    {
        write_LCD(*s++);                                      /* write character and advance pointer */
    }
}

void init_lcd(void)                                           /* initialise the LCD */
{
    delay(10);                                                /* allow LCD time to power up */
    cmd_lcd(0x38);                                            /* 8-bit mode, 2 lines */
    cmd_lcd(0x0E);                                            /* display on, cursor on */
    cmd_lcd(0x06);                                            /* auto-increment cursor */
    cmd_lcd(0x01);                                            /* clear display */
}

void main()                                                   /* program entry point */
{
    init_lcd();                                               /* initialise the LCD */
    while (1)                                                 /* repeat forever */
    {
        cmd_lcd(0x01);                                        /* clear the display */
        cmd_lcd(0x80);                                        /* cursor to start of line 1 */
        display(" ECE-B"); /* NOTE: the record first wrote
                              display("ABCD") here and struck it
                              out; final version shows " ECE-B" */
        delay(5000);                                          /* hold the message on screen */
    }
}

/* Output: LCD line 1 shows " ECE-B", cleared and refreshed every
 * ~5 s. (Proteus screenshot in the record shows "ECE-B MPMC Lab_".) */
