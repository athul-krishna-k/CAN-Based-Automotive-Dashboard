/*
 * File:   main.c
 * Author: Athul Krishna K
 *         25031_023
 *
 * Created on 4 July, 2026, 1:17 PM
 * ECU3: Display and Monitoring ECU
 *
 * Receives vehicle data through CAN communication
 * and displays speed, gear, RPM, and indicator status on CLCD.
 */



#include <xc.h>
#include <stdint.h>
#include "can.h"
#include "clcd.h"
#include "MSG_ID.h"
#include "message_handler.h"
#include "timer0.h"


// Initialize LED pins
static void init_leds(void)
{
    // Configure PORTB pins as output
    TRISB = 0x00;

    // Clear PORTB output
    PORTB = 0x00;
}


// Initialize all peripherals
static void init_config(void)
{
    // Initialize CLCD module
    init_clcd();

    // Initialize LED pins
    init_leds();

    // Initialize CAN communication
    init_can();

    // Display parameter names on CLCD
    clcd_print("SPD GEAR RPM IND", LINE1(0));
}


// Main function
void main(void)
{
    // Initialize peripherals
    init_config();

    // Continuously process CAN data
    while(1)
    {
        // Receive CAN messages and update display
        process_canbus_data();
    }
}