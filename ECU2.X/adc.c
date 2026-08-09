#include <xc.h>
#include "adc.h"

void init_adc(void)
{
    /* Selecting right justified ADRES Registers order */
    ADFM = 1;

    /*
     * Acquisition time selection bits
     * Set for 4 Tad
     */
    ACQT2 = 0;
    ACQT1 = 1;
    ACQT0 = 0;

    /* Configure AN4 as Analog, remaining pins as Digital */
    ADCON1 = 0x0B;

    /*
     * Selecting the conversion clock of Fosc / 32
     * Our device frequency is 20 MHz
     */
    ADCS0 = 0;
    ADCS1 = 1;
    ADCS2 = 0;

    /* Stop the conversion to start with */
    GODONE = 0;

    /* Voltage reference = VDD and VSS */
    VCFG1 = 0;
    VCFG0 = 0;

    /* Clear ADC result registers */
    ADRESH = 0;
    ADRESL = 0;

    /* Turn ON the ADC module */
    ADON = 1;
}

unsigned short read_adc(unsigned char channel)
{
    unsigned short reg_val;

    /* Select ADC channel */
    ADCON0 = (ADCON0 & 0xC3) | (channel << 2);

    /* Start conversion */
    GO = 1;
    while (GO);

    reg_val = (ADRESH << 8) | ADRESL;

    return reg_val;
}