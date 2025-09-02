/**
 * @file distance_sensors.c
 *
 * @brief distance sensors related
 */

#include "distance_sensors.h"
#include "led.h"

/*****************************************
 * DEFINES
 *****************************************/
#define NUM_DIST_SENSOR 9

/*****************************************
 * LOW LEVEL MODULES
 *****************************************/

bool distance_sensor_read(distance_sensor_type sensor) {
    switch (sensor) {
        case DIST_SENSOR_WATCH_LEFT_SIDE:
            return HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5);
            break;

        case DIST_SENSOR_WATCH_LEFT_WIDE:
            return HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4);
            break;

        case DIST_SENSOR_WATCH_LEFT_CENTER:
            return HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3);
            break;

        case DIST_SENSOR_WATCH_LEFT_MID:
            return HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2);
            break;

        case DIST_SENSOR_ATTACK:
            return HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1);
            break;

        case DIST_SENSOR_WATCH_RIGHT_MID:
            return HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
            break;

        case DIST_SENSOR_WATCH_RIGHT_CENTER:
            return HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_15);
            break;

        case DIST_SENSOR_WATCH_RIGHT_WIDE:
            return HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_14);
            break;

        case DIST_SENSOR_WATCH_RIGHT_SIDE:
            return HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);
            break;

        default:
            return GPIO_PIN_SET;
            break;
    }
}

/*****************************************
 * MID LEVEL MODULES
 *****************************************/

uint8_t active_distance_sensors() {
    return (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_SIDE) +
            watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_WIDE) +
            watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_CENTER) +
            watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_MID) +
            watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_MID) +
            watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_CENTER) +
            watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_WIDE) +
            watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_SIDE));
}

uint8_t watch_sensor_status() {
    uint8_t values = 0b0;

    for (int i = 0; i < NUM_DIST_SENSOR - 1; i++) {
        // Seeing Bit -> Set
        if (distance_sensor_read(i) == GPIO_PIN_RESET) {
            values |= (1 << (i - 1));
        }

        // Not Seeing Bit -> Reset
        else if (distance_sensor_read(i) == GPIO_PIN_SET) {
            values &= ~(1 << (i - 1));
        }
    }

    return values;
}

bool watch_sensor_seeing(distance_sensor_type sensor) {
    return distance_sensor_read(sensor) == GPIO_PIN_RESET;
}

bool attack_sensor_seeing() {
    return distance_sensor_read(DIST_SENSOR_ATTACK) == GPIO_PIN_RESET;
}
