/* Program      : Generate a ramp (sawtooth) wave using an 8-bit DAC
 * Connections  : DAC data input connected to port P1.
 * Compiler     : Keil C51
 */
#include <reg51.h>
#define DAC P1

void main(void)                                              /* program entry point */
{
    unsigned int i;                                          /* DAC output code counter */
    while (1)                                                /* repeat forever */
    {
        for (i = 0; i < 255; i++)                            /* count up through codes 0..254 */
            DAC = (unsigned char)i; /* Increase DAC code */
    }
}

/* Output: Repeating rising sawtooth waveform at DAC output. */
