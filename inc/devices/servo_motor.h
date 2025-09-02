/**
 * @file servo_motor.h
 *
 * @brief servo motor related
 */

#ifndef __SERVO_MOTOR_H__
#define __SERVO_MOTOR_H__

#include "tim.h"
#include <stdint.h>
#include <stdio.h>

/*****************************************
 * DEFINES
 *****************************************/

/*****************************************
 * LOW LEVEL MODULES
 *****************************************/

/**
 * @brief Control servo motor position. Raw Input 0-10000
 */
void servo_motor_control(int servo_counter_period);

#endif // __SERVO_MOTOR_H__
