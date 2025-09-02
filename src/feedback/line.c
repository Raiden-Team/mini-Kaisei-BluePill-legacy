/**
 * @file line_sensors.c
 *
 * @brief line sensors related
 */

#include "line.h"

#include "mcu.h"
#include "line_sensors.h"

/*****************************************
 * DEFINES
 *****************************************/

/*****************************************
 * HIGH LEVEL MODULES
 *****************************************/

/*****************
 * FRONT
 *****************/

bool frontal_any_on_line() {
    return (line_sensor_on_line(LINE_SENSOR_FRONT_RIGHT) == TRUE ||
            line_sensor_on_line(LINE_SENSOR_FRONT_LEFT) == TRUE);
}

bool frontal_right_on_line() {
    return (line_sensor_on_line(LINE_SENSOR_FRONT_RIGHT) == TRUE &&
            line_sensor_on_line(LINE_SENSOR_FRONT_LEFT) == FALSE);
}

bool frontal_left_on_line() {
    return (line_sensor_on_line(LINE_SENSOR_FRONT_RIGHT) == FALSE &&
            line_sensor_on_line(LINE_SENSOR_FRONT_LEFT) == TRUE);
}

bool frontal_both_on_line() {
    return (line_sensor_on_line(LINE_SENSOR_FRONT_RIGHT) == TRUE &&
            line_sensor_on_line(LINE_SENSOR_FRONT_LEFT) == TRUE);
}

/*****************
 * REAR
 *****************/

bool rear_any_on_line() {
    return (line_sensor_on_line(LINE_SENSOR_REAR_RIGHT) == TRUE || line_sensor_on_line(LINE_SENSOR_REAR_LEFT) == TRUE);
}

bool rear_right_on_line() {
    return (line_sensor_on_line(LINE_SENSOR_REAR_RIGHT) == TRUE && line_sensor_on_line(LINE_SENSOR_REAR_LEFT) == FALSE);
}

bool rear_left_on_line() {
    return (line_sensor_on_line(LINE_SENSOR_REAR_RIGHT) == FALSE && line_sensor_on_line(LINE_SENSOR_REAR_LEFT) == TRUE);
}

bool rear_both_on_line() {
    return (line_sensor_on_line(LINE_SENSOR_REAR_RIGHT) == TRUE &&
            line_sensor_on_line(LINE_SENSOR_REAR_LEFT) == TRUE);
}
