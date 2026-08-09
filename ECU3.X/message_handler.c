#include <xc.h>
#include <string.h>

#include "message_handler.h"
#include "MSG_ID.h"
#include "can.h"
#include "clcd.h"

// #include "uart.h"                 


// Store LED and indicator status
volatile unsigned char led_state = LED_OFF;
volatile unsigned char status = e_ind_off;


// Display received speed value
void handle_speed_data(uint8_t *data, uint8_t len)
{
    // Display speed digits on CLCD
    clcd_putch((data[0] / 100) % 10 + '0', LINE2(0));
    clcd_putch((data[0] / 10) % 10 + '0', LINE2(1));
    clcd_putch(data[0] % 10 + '0', LINE2(2));
}


// Display received gear value
void handle_gear_data(uint8_t *data, uint8_t len)
{
    // Display gear character
    clcd_putch(*data, LINE2(4));
}


// Display received RPM value
void handle_rpm_data(uint8_t *data, uint8_t len)
{
    // Display RPM string on CLCD
    for(unsigned int i = 0; i < len; i++)
    {
        clcd_putch(data[i], LINE2(6 + i));
    }
}


// Control indicator LEDs and display status
void handle_indicator_data(uint8_t *data, uint8_t len)
{
    static unsigned char toggle = 0;

    // Toggle indicator state for blinking
    toggle = !toggle;


    // Left indicator ON
    if(*data == 1)
    {
        if(toggle)
            LEFT_IND_ON();
        else
            LEFT_IND_OFF();

        RIGHT_IND_OFF();

        clcd_print("<  ", LINE2(13));
    }


    // Indicator OFF
    if(*data == 0)
    {
        LEFT_IND_OFF();
        RIGHT_IND_OFF();

        clcd_print("OFF", LINE2(13));
    }


    // Right indicator ON
    if(*data == 2)
    {
        if(toggle)
            RIGHT_IND_ON();
        else
            RIGHT_IND_OFF();

        LEFT_IND_OFF();

        clcd_print("  >", LINE2(13));
    }


    // Hazard indicator ON
    if(*data == 3)
    {
        if(toggle)
        {
            LEFT_IND_ON();
            RIGHT_IND_ON();
        }
        else
        {
            LEFT_IND_OFF();
            RIGHT_IND_OFF();
        }

        clcd_print("< >", LINE2(13));
    }
}


// Receive and process CAN messages
void process_canbus_data(void)
{
    uint16_t msg_id;
    uint8_t data[8];
    uint8_t len;


    // Receive CAN message
    can_receive(&msg_id, data, &len);


    // Process message based on CAN ID
    switch(msg_id)
    {
        case SPEED_MSG_ID:
            handle_speed_data(data, len);
            break;


        case GEAR_MSG_ID:
            handle_gear_data(data, len);
            break;


        case RPM_MSG_ID:
            handle_rpm_data(data, len);
            break;


        case INDICATOR_MSG_ID:
            handle_indicator_data(data, len);
            break;
    }
}