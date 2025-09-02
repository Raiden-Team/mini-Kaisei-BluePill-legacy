/**
 * @file servo_motor.c
 *
 * @brief servo motor related
 */

#include "servo_motor.h"

/*****************************************
 * LOW LEVEL MODULES
 *****************************************/
void servo_motor_control(int servo_counter_period) {
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, servo_counter_period);
}
