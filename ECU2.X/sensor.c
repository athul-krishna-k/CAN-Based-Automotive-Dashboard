#include "ECU2_sensor.h"
#include "adc.h"
#include "can.h"
#include "MSG_ID.h"
// #include "uart.h" 

char rpm_str[5];

uint16_t get_rpm()
{
    // Step 1: Read ADC and convert to speed
    unsigned short int speed;
    speed = (unsigned short)(read_adc(CHANNEL4) / 10.23);

    // Step 2: Calculate RPM
    unsigned int rpm = speed * 60;

    // Step 3: Convert RPM to ASCII string (max 4 digits)
    rpm_str[0] = ((rpm / 1000) % 10) + '0';   // Thousands
    rpm_str[1] = ((rpm / 100) % 10) + '0';    // Hundreds
    rpm_str[2] = ((rpm / 10) % 10) + '0';     // Tens
    rpm_str[3] = (rpm % 10) + '0';            // Ones
    rpm_str[4] = '\0';

    // UART debugging (not used)
    // puts("RPM: ");
    // puts(rpm_str);
    // puts("\n\r");

    return rpm;
}


unsigned char pre_key = ALL_RELEASED;

IndicatorStatus process_indicator()
{
    unsigned char key = read_digital_keypad(STATE_CHANGE);

    if (key != ALL_RELEASED)
    {
        pre_key = key;
    }

    if (pre_key == SWITCH1)          // Left Indicator
    {
        return e_ind_left;
    }
    else if (pre_key == SWITCH3)     // Right Indicator
    {
        return e_ind_right;
    }
    else if (pre_key == SWITCH2)     // Indicator OFF
    {
        return e_ind_off;
    }
    else if (pre_key == SWITCH4)     // Hazard
    {
        return e_ind_hazard;
    }

    return e_ind_off;
}