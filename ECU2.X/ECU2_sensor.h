#ifndef ECU2_SENSOR_H
#define ECU2_SENSOR_H

#include <stdint.h>
#include <xc.h>
#include "digital_keypad.h"

/* ADC Channels */
#define RPM_ADC_CHANNEL          0x04
#define ENG_TEMP_ADC_CHANNEL     0x06

/* LED States */
#define LED_OFF                  0
#define LED_ON                   1

/* Indicator Control Macros */
#define RIGHT_IND_ON()           (PORTB |= 0xC0)
#define RIGHT_IND_OFF()          (PORTB &= ~0xC0)

#define LEFT_IND_ON()            (PORTB |= 0x03)
#define LEFT_IND_OFF()           (PORTB &= ~0x03)

#define HAZARD_ON()              (PORTB |= 0xC3)
#define HAZARD_OFF()             (PORTB &= ~0xC3)

/* Indicator Status */
typedef enum
{
    e_ind_off,
    e_ind_left,
    e_ind_right,
    e_ind_hazard
} IndicatorStatus;

/* Global Variables */
extern volatile IndicatorStatus prev_ind_status;
extern volatile IndicatorStatus cur_ind_status;
extern volatile unsigned char led_state;

extern char rpm_str[5];

/* Function Prototypes */
uint16_t get_rpm(void);
uint16_t get_engine_temp(void);
IndicatorStatus process_indicator(void);

#endif /* ECU2_SENSOR_H */