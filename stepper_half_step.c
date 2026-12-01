/* Program      : Interface stepper motor to 8051 MC in 3 modes of operation at P2 (8051 C)
 * Description  : HALF DRIVE MODE - wave and full-step sequences
 *                interleaved. Phase sequence on P2:
 *                08, 0C, 04, 06, 02, 03, 01, 09.
 * Compiler     : Keil C51
 * Source       : Lab record, page 25 (half drive main)
 * NOTE         : The record lists the three drive modes as separate
 *                main() versions on one page; this file is the half
 *                drive version (see stepper_wave_drive.c and
 *                stepper_full_step.c for the others).
 */
#include <reg51.h>

void delay(unsigned int t)          /* delay of t milliseconds */
{
    unsigned int i, j;              /* delay loop counters */
    for (i = 0; i < t; i++)         /* outer loop: t iterations */
        for (j = 0; j < 1275; j++)  /* inner loop: ~1 ms at 12 MHz */
            ;                       /* empty body: busy-wait */
}

/* Half drive mode */
void main()                         /* program entry point */
{
    while (1)                       /* repeat forever */
    {
        P2 = 0x08; delay(200);      /* step 1: coil A */
        P2 = 0x0C; delay(200);      /* step 2: coils A+B */
        P2 = 0x04; delay(200);      /* step 3: coil B */
        P2 = 0x06; delay(200);      /* step 4: coils B+C */
        P2 = 0x02; delay(200);      /* step 5: coil C */
        P2 = 0x03; delay(200);      /* step 6: coils C+D */
        P2 = 0x01; delay(200);      /* step 7: coil D */
        P2 = 0x09; delay(200);      /* step 8: coils D+A */
    }
}

/* Output: Stepper rotates continuously in half drive mode, 8
 * half-steps per cycle, each held ~200 ms. */
