
#include "ECU1_sensor.h"       // Include sensor header for function declarations
#include "adc.h"               // Include ADC functions
#include "can.h"               // Include CAN functions
#include "MSG_ID.h"            // Include CAN message ID definitions
// #include "uart.h"           

char str[4];                   // String to store speed as ASCII characters

// Function to read and return speed value
uint16_t get_speed()
{
    unsigned short adc_val;
    unsigned short speed;

    adc_val = read_adc(CHANNEL4);

    if (adc_val > 1000)
        speed = 100;
    else
        speed = ((unsigned long)adc_val * 100) / 1023;

    str[0] = (speed / 100) % 10 + '0';
    str[1] = (speed / 10) % 10 + '0';
    str[2] = (speed % 10) + '0';
    str[3] = '\0';

    // UART debugging (not used)
    // puts("Speed: ");
    // puts(str);
    // puts("\r\n");

    return speed;
}

// Function to read and return current gear position
unsigned char get_gear_pos()
{
    static char gear[] = "N12345R";       // Gear sequence: N,1,2,3,4,5,R
    static unsigned char index = 0;       // Start at Neutral

    unsigned char key = read_digital_keypad(STATE_CHANGE);

    if (key == GEAR_UP)
    {
        if (index < 6)
        {
            index++;
        }
    }
    else if (key == GEAR_DOWN)
    {
        if (index > 0)
        {
            index--;
        }
    }

    return gear[index];
}

