/**
 * @file line.h
 *
 * @brief line
 */

#ifndef __LINE_H__
#define __LINE_H__

#include <stdbool.h>
#include <stdint.h>

/*****************************************
 * DEFINES
 *****************************************/

/*****************************************
 * HIGH LEVEL MODULES
 *****************************************/

/*****************
 * FRONT
 *****************/

/**
 * @brief Get if any frontal sensor in on line
 *
 * @return If any frontal sensor in on line
 *
 */
bool frontal_any_on_line();

bool frontal_right_on_line();

bool frontal_left_on_line();

bool frontal_both_on_line();

/*****************
 * REAR
 *****************/

/**
 * @brief Get if rear sensors are on line
 *
 * @return If rear of robot is on line.
 *
 */
bool rear_any_on_line();

bool rear_right_on_line();

bool rear_left_on_line();

bool rear_both_on_line();

#endif // __LINE_H__
