# CAN-Based Automotive Dashboard

## About

A CAN-based automotive dashboard project developed using **PIC18F4580** microcontrollers and **Embedded C**.

The project consists of three ECUs communicating through the **CAN bus**.

## ECUs

### ECU1 – Speed and Gear
- Reads vehicle speed using ADC.
- Reads gear using digital keypad.
- Sends speed and gear data through CAN.

### ECU2 – RPM and Indicator
- Handles RPM information.
- Handles turn indicators.
- Sends RPM and indicator data through CAN.

### ECU3 – Dashboard
- Receives data from the CAN bus.
- Displays speed, gear, RPM and indicator status on a **16x2 CLCD**.

## CAN Message IDs

| Data | CAN ID |
|---|---|
| Speed | `0x10` |
| Gear | `0x20` |
| RPM | `0x30` |
| Indicator | `0x50` |

## Hardware

- PIC18F4580
- CAN Transceiver
- 16x2 CLCD
- Digital Keypad
- Potentiometer
- LEDs
- 20 MHz Crystal

## Software

- Embedded C
- MPLAB X IDE
- XC8 Compiler

## Concepts Used

- CAN Communication
- ADC
- GPIO
- Digital Keypad
- CLCD
- Timer0
- UART
- Multi-ECU Communication
