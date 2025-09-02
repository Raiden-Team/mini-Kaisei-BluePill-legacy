/**
 * @file flag.h
 *
 * @brief Flag related
 */

#ifndef __FLAG_H__
#define __FLAG_H__

#include "tim.h"
#include <stdint.h>
#include <stdio.h>

/*****************************************
 * DEFINES
 *****************************************/
#define SERVO_LEFT (450)
#define SERVO_CENTER (760)
#define SERVO_RIGHT (1050)

/*****************************************
 * MID LEVEL MODULES
 *****************************************/

/**
 * @brief Turn flag 100% to left
 */
void flag_set_left();

/**
 * @brief Turn flag to center
 */
void flag_set_center();

/**
 * @brief Turn flag 100% to right
 */
void flag_set_right();

#endif // __FLAG_H__
