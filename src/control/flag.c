/**
 * @file flag.c
 *
 * @brief flag related
 */

#include "flag.h"

#include "servo_motor.h"

/*****************************************
 * MID LEVEL MODULES
 *****************************************/

void flag_set_left() {
    servo_motor_control(SERVO_LEFT);
}

void flag_set_center() {
    servo_motor_control(SERVO_CENTER);
}

void flag_set_right() {
    servo_motor_control(SERVO_RIGHT);
}
