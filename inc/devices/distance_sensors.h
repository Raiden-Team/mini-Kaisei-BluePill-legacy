/**
 * @file distance_sensors.h
 *
 * @brief distance sensors related
 */

#ifndef __DISTANCE_SENSORS_H__
#define __DISTANCE_SENSORS_H__

#include "gpio.h"
#include <stdbool.h>
#include <stdint.h>

/*****************************************
 * DEFINES
 *****************************************/

typedef enum {
    DIST_SENSOR_WATCH_LEFT_SIDE,
    DIST_SENSOR_WATCH_LEFT_WIDE,
    DIST_SENSOR_WATCH_LEFT_CENTER,
    DIST_SENSOR_WATCH_LEFT_MID,
    DIST_SENSOR_WATCH_RIGHT_MID,
    DIST_SENSOR_WATCH_RIGHT_CENTER,
    DIST_SENSOR_WATCH_RIGHT_WIDE,
    DIST_SENSOR_WATCH_RIGHT_SIDE,
    DIST_SENSOR_ATTACK
} distance_sensor_type;

/*****************************************
 * LOW LEVEL MODULES
 *****************************************/

/**
 * @brief Read distance sensor value from GPIO pin.
 *
 * @param sensor uint16_t
 *
 * @return Value of the sensor
 *
 */
bool distance_sensor_read(distance_sensor_type sensor);

/*****************************************
 * MID LEVEL MODULES
 *****************************************/

/**
 * @brief return number of active sensors
 *
 * @return active sensors sum
 *
 */
uint8_t active_distance_sensors();

/**
 * @brief Read value from all watch distance sensors
 *
 * @return Bit-to-bit mapping of the sensors status
 *
 */
uint8_t watch_sensor_status();

/**
 * @brief return if watch sensor is seeing
 *
 * @param sensor watch sensor
 *
 * @return if watch sensor is seeing
 *
 */
bool watch_sensor_seeing(distance_sensor_type sensor);

/**
 * @brief return if attack sensor is seeing
 *
 * @return if attack sensor is seeing
 *
 */
bool attack_sensor_seeing();

#endif // __DISTANCE_SENSORS_H__
