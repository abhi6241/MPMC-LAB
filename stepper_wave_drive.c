/* Program      : Interface stepper motor to 8051 MC in 3 modes of operation at P2 (8051 C)
 * Description  : WAVE DRIVE MODE - exactly one phase energized at a
 *                time. Phase sequence on P2: 08, 04, 02, 01.
 * Compiler     : Keil C51
 * Source       : Lab record, page 25 (wave drive main)
 * NOTE         : The record lists the three drive modes as separate
 *                main() versions on one page; this file is the wave
 *                drive version (see stepper_full_step.c and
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

/* wave drive mode */
void main()                         /* program entry point */
{
    while (1)                       /* repeat forever */
    {
        P2 = 0x08; delay(200);      /* step 1: coil A */
        P2 = 0x04; delay(200);      /* step 2: coil B */
        P2 = 0x02; delay(200);      /* step 3: coil C */
        P2 = 0x01; delay(200);      /* step 4: coil D */
    }
}

/* Output: Stepper rotates continuously in wave drive mode, one phase
 * per step, stepping every ~200 ms. */
