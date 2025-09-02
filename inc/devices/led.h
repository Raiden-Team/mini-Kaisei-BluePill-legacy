/**
 * @file led.h
 *
 * @brief led related
 */

#ifndef __LED_H__
#define __LED_H__

#include "gpio.h"
#include <stdbool.h>
#include <stdint.h>

/*****************************************
 * DEFINITIONS
 *****************************************/
typedef enum {
    LED_1 = 1,
    LED_2
} led_type;

typedef enum {
    LED_RESET,
    LED_SET,
    LED_TOGGLE
} led_action_type;

/*****************************************
 * LOW LEVEL MODULES
 *****************************************/

/**
 * @brief Control led GPIO pin.
 *
 * @param led led to be controlled
 * @param led_action action defined for the led
 *
 */
void led_control(led_type led, led_action_type led_action);

#endif // __LED_H__
