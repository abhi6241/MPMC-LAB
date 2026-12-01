/* Program      : Generate sine wave using lookup table (8051 C)
 * Connections  : DAC data input on port P1.
 * Compiler     : Keil C51
 * Source       : Lab record, page 27 (c)
 */
#include <reg51.h>

void delay()                                                 /* delay between DAC samples */
{
    unsigned int i;                                          /* delay loop counter */
    for (i = 0; i < 500; i++)                                /* short pause between samples */
        ;                                                    /* empty body: busy-wait */
}

void main()                                                  /* program entry point */
{
    /* NOTE: record declares wave[12] but lists only 11 values;
     * transcribed as printed (wave[11] stays 0). */
    unsigned char wave[12] = {128, 192, 238, 255, 192, 128,  /* lookup table of sine-wave samples */
                              64, 17, 0, 17, 64};            /* remaining sine-table values */
    unsigned char x;                                         /* index into the waveform table */
    while (1)                                                /* repeat forever */
    {
        for (x = 0; x < 12; x++)                             /* step through all 12 samples */
        {
            P1 = wave[x];                                    /* send next sample to the DAC on P1 */
            delay();                                         /* hold each sample briefly */
        }
    }
}

/* Output: Repeating sine-like waveform at the DAC output (P1). */
