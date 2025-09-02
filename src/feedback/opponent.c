/**
 * @file opponent.c
 *
 * @brief opponent feedback by the distance sensors related
 */

#include "opponent.h"

#include "mcu.h"
#include "distance_sensors.h"
#include "led.h"

/*****************************************
 * DEFINES
 *****************************************/
#define DIST_SENSOR_WATCH_LEFT_SIDE_ANGLE (-80)
#define DIST_SENSOR_WATCH_LEFT_WIDE_ANGLE (-50)
#define DIST_SENSOR_WATCH_LEFT_MID_ANGLE (-25)
#define DIST_SENSOR_WATCH_LEFT_CENTER_ANGLE (-10)
#define DIST_SENSOR_WATCH_CENTER_ANGLE (0)
#define DIST_SENSOR_WATCH_RIGHT_CENTER_ANGLE (10)
#define DIST_SENSOR_WATCH_RIGHT_MID_ANGLE (25)
#define DIST_SENSOR_WATCH_RIGHT_WIDE_ANGLE (50)
#define DIST_SENSOR_WATCH_RIGHT_SIDE_ANGLE (80)

/*****************************************
 * PRIVATE VARIABLES
 *****************************************/

opponent_watch_status_type opponent_watch_status_current = FEEDBACK_WATCH_HIDDEN;
opponent_watch_status_type opponent_watch_status_previous = FEEDBACK_WATCH_HIDDEN;

opponent_attack_status_type opponent_attack_status_current = FEEDBACK_ATTACK_NOT;
opponent_attack_status_type opponent_attack_status_previous = FEEDBACK_ATTACK_NOT;

uint8_t watch_sensor_status_current;

/*****************************************
 * OPPONENT POSITION
 *****************************************/

float opponent_position() {
    // position is sum of angles divided by active sensors

    /*
     * float angle = (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_SIDE) * DIST_SENSOR_WATCH_LEFT_SIDE_ANGLE +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_WIDE) * DIST_SENSOR_WATCH_LEFT_WIDE_ANGLE +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_CENTER) * DIST_SENSOR_WATCH_LEFT_CENTER_ANGLE +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_MID) * DIST_SENSOR_WATCH_LEFT_MID_ANGLE +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_MID) * DIST_SENSOR_WATCH_RIGHT_MID_ANGLE +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_CENTER) * DIST_SENSOR_WATCH_RIGHT_CENTER_ANGLE +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_WIDE) * DIST_SENSOR_WATCH_RIGHT_WIDE_ANGLE +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_SIDE) * DIST_SENSOR_WATCH_RIGHT_SIDE_ANGLE) /
     *            (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_SIDE) +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_WIDE) +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_CENTER) +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_MID) +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_MID) +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_CENTER) +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_WIDE) +
     *             watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_SIDE));
     */

    float angle = (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_WIDE) * DIST_SENSOR_WATCH_LEFT_WIDE_ANGLE +
                   watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_CENTER) * DIST_SENSOR_WATCH_LEFT_CENTER_ANGLE +
                   watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_MID) * DIST_SENSOR_WATCH_LEFT_MID_ANGLE +
                   watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_MID) * DIST_SENSOR_WATCH_RIGHT_MID_ANGLE +
                   watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_CENTER) * DIST_SENSOR_WATCH_RIGHT_CENTER_ANGLE +
                   watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_WIDE) * DIST_SENSOR_WATCH_RIGHT_WIDE_ANGLE) /
                  (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_WIDE) +
                   watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_CENTER) +
                   watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_MID) +
                   watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_MID) +
                   watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_CENTER) +
                   watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_WIDE));

    return angle / 25;
}

/*****************************************
 * WATCH STATUS
 *****************************************/

opponent_watch_status_type opponent_watch_status() {
    // Variable
    watch_sensor_status_current = watch_sensor_status();

    // LEFT SIDE
    if ((watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_SIDE) == TRUE) &&
        (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_WIDE) == FALSE) &&
        (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_MID) == FALSE)) {
        return FEEDBACK_WATCH_SIDE_LEFT;
    }

    // RIGHT SIDE
    else if ((watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_SIDE) == TRUE) &&
             (watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_WIDE) == FALSE) &&
             (watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_MID) == FALSE)) {
        return FEEDBACK_WATCH_SIDE_RIGHT;
    }

    // FRONTAL
    else if (watch_sensor_status() != 0b0) {
        return FEEDBACK_WATCH_FRONTAL;
    }

    // HIDDEN
    else {
        return FEEDBACK_WATCH_HIDDEN;
    }
}

void opponent_watch_status_reset() {
    // Reset
    opponent_watch_status_previous = FEEDBACK_WATCH_HIDDEN;
    opponent_watch_status_current = FEEDBACK_WATCH_HIDDEN;
}

void opponent_watch_status_update() {
    // Update Previous Status
    opponent_watch_status_previous = opponent_watch_status_current;

    // Update Current Status
    opponent_watch_status_current = opponent_watch_status();
}

opponent_watch_status_type opponent_watch_status_get_current() {
    return opponent_watch_status_current;
}

opponent_watch_status_type opponent_watch_status_get_previous() {
    return opponent_watch_status_previous;
}

/*****************************************
 * ATTACK STATUS
 *****************************************/

opponent_attack_status_type opponent_attack_status() {
    // ATTACK CENTER CONDITION
    if (((attack_sensor_seeing() == TRUE) && (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_MID) == TRUE)) ||
        ((attack_sensor_seeing() == TRUE) && (watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_MID) == TRUE))) {
        return FEEDBACK_ATTACK_CENTER;
    }

    // ATTACK LEFT CONDITION
    else if ((attack_sensor_seeing() == TRUE) && (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_MID) == TRUE)) {
        return FEEDBACK_ATTACK_LEFT;
    }

    // ATTACK RIGHT CONDITION
    else if ((attack_sensor_seeing() == TRUE) && (watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_MID) == TRUE)) {
        return FEEDBACK_ATTACK_RIGHT;
    }

    // ATTACK NO CONDITION
    else {
        return FEEDBACK_ATTACK_NOT;
    }
}

void opponent_attack_status_reset() {
    // Reset
    opponent_attack_status_previous = FEEDBACK_ATTACK_NOT;
    opponent_attack_status_current = FEEDBACK_ATTACK_NOT;
}

void opponent_attack_status_update() {
    // Update Previous Status
    opponent_attack_status_previous = opponent_attack_status_current;

    // Update Current Status
    opponent_attack_status_current = opponent_attack_status();
}

opponent_attack_status_type opponent_attack_status_get_current() {
    return opponent_attack_status_current;
}

opponent_attack_status_type opponent_attack_status_get_previous() {
    return opponent_attack_status_previous;
}
