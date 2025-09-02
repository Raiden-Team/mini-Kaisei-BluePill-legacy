/**
 * @file opponent.h
 *
 * @brief opponent feedback by the distance sensors related
 */

#ifndef __OPPONENT_H__
#define __OPPONENT_H__

#include <stdbool.h>
#include <stdint.h>

/*****************************************
 * DEFINES
 *****************************************/

typedef enum {
    FEEDBACK_WATCH_HIDDEN,
    FEEDBACK_WATCH_SIDE_LEFT,
    FEEDBACK_WATCH_SIDE_RIGHT,
    FEEDBACK_WATCH_FRONTAL
} opponent_watch_status_type;

typedef enum {
    FEEDBACK_ATTACK_NOT,
    FEEDBACK_ATTACK_LEFT,
    FEEDBACK_ATTACK_CENTER,
    FEEDBACK_ATTACK_RIGHT
} opponent_attack_status_type;

/*****************************************
 * OPPONENT POSITION
 *****************************************/

/**
 * @brief return opponent position based on watch sensors angles, position is Angle divided by 25 (25° -> 1)
 *
 * @return opponent position
 *
 */
float opponent_position();

/*****************************************
 * WATCH STATUS
 *****************************************/

/**
 * @brief get OPPONENT WATCH STATUS based on watch sensors
 *
 * @return OPPONENT WATCH STATUS based on opponent_watch_status_type
 *
 */
opponent_watch_status_type opponent_watch_status();

/**
 * @brief reset OPPONENT WATCH STATUS
 *
 * @return OPPONENT WATCH STATUS based on opponent_watch_status_type
 *
 */
void opponent_watch_status_reset();

/**
 * @brief update OPPONENT WATCH STATUS
 *
 * @return OPPONENT WATCH STATUS based on opponent_watch_status_type
 *
 */
void opponent_watch_status_update();

/**
 * @brief return OPPONENT WATCH STATUS CURRENT
 *
 * @return OPPONENT WATCH STATUS based on opponent_watch_status_type
 *
 */
opponent_watch_status_type opponent_watch_status_get_current();

/**
 * @brief return OPPONENT WATCH STATUS PREVIOUS
 *
 * @return OPPONENT WATCH STATUS based on opponent_watch_status_type
 *
 */
opponent_watch_status_type opponent_watch_status_get_previous();

/*****************************************
 * ATTACK STATUS
 *****************************************/

/**
 * @brief get OPPONENT ATTACK STATUS based on sensors
 *
 * @return OPPONENT ATTACK STATUS based on opponent_attack_status_type
 *
 */
opponent_attack_status_type opponent_attack_status();

/**
 * @brief reset OPPONENT ATTACK STATUS
 *
 * @return OPPONENT ATTACK STATUS based on opponent_attack_status_type
 *
 */
void opponent_attack_status_reset();

/**
 * @brief update OPPONENT ATTACK STATUS
 *
 * @return OPPONENT ATTACK STATUS based on opponent_attack_status_type
 *
 */
void opponent_attack_status_update();

/**
 * @brief return OPPONENT ATTACK STATUS CURRENT
 *
 * @return OPPONENT ATTACK STATUS based on opponent_watch_status_type
 *
 */
opponent_attack_status_type opponent_attack_status_get_current();

/**
 * @brief return OPPONENT ATTACK STATUS PREVIOUS
 *
 * @return OPPONENT ATTACK STATUS based on opponent_watch_status_type
 *
 */
opponent_attack_status_type opponent_attack_status_get_previous();

#endif // __OPPONENT_H__
