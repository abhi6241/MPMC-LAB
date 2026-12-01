/* Program      : Interface stepper motor to 8051 MC in 3 modes of operation at P2 (8051 C)
 * Description  : FULL DRIVE MODE - two adjacent phases energized at a
 *                time. Phase sequence on P2: 0C, 06, 03, 09.
 * Compiler     : Keil C51
 * Source       : Lab record, page 25 (full drive main)
 * NOTE         : The record lists the three drive modes as separate
 *                main() versions on one page; this file is the full
 *                drive version (see stepper_wave_drive.c and
 *                stepper_half_step.c for the others).
 */
#include <reg51.h>

void delay(unsigned int t)          /* delay of t milliseconds */
{
    unsigned int i, j;              /* delay loop counters */
    for (i = 0; i < t; i++)         /* outer loop: t iterations */
        for (j = 0; j < 1275; j++)  /* inner loop: ~1 ms at 12 MHz */
            ;                       /* empty body: busy-wait */
}

/* full drive mode */
void main()                         /* program entry point */
{
    while (1)                       /* repeat forever */
    {
        P2 = 0x0C; delay(200);      /* step 1: coils A+B on */
        P2 = 0x06; delay(200);      /* step 2: coils B+C on */
        P2 = 0x03; delay(200);      /* step 3: coils C+D on */
        P2 = 0x09; delay(200);      /* step 4: coils D+A on */
    }
}

/* Output: Stepper rotates continuously in full drive mode, two
 * adjacent phases per step, stepping every ~200 ms. */
