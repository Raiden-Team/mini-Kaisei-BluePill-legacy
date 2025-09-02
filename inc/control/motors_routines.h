/**
 * @file motors_routines.h
 *
 * @brief motors routines related
 */

#ifndef __MOTORS_ROUTINES_H__
#define __MOTORS_ROUTINES_H__

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/*****************************************
 * DEFINES
 *****************************************/
typedef enum {
    STEP_DIRECTION_BACK,
    STEP_DIRECTION_AHEAD
} routine_step_direction_type;

typedef struct {
    uint32_t                    step_timer;

    routine_step_direction_type step_direction;
    uint8_t                     step_count;
    uint8_t                     step_cycles;

    // MOVEMENT
    uint32_t                    step_speed;
    uint32_t                    step_wait_time;
    uint32_t                    step_move_time;

    // COUNTS
    uint32_t                    step_ahead_count_max;
    uint32_t                    step_back_count_max;
} routine_step_config_type;

/*****************************************
 * HIGH LEVEL MODULES
 *****************************************/

/*****************
 * STEP ROUTINE
 *****************/

/**
 * @brief Get cycles of STEP routine
 */
uint8_t routine_step_get_cycles(routine_step_config_type* routine_step_config);

/**
 * @brief Set the initial conditions for the STEP routine
 */
void routine_step_reset(routine_step_config_type* routine_step_config, uint32_t step_speed, uint32_t step_wait_time,
                        uint32_t step_move_time, uint32_t step_ahead_count_max, uint32_t step_back_count_max);

/**
 * @brief Set the STEP routine to run
 */
void routine_step_run(routine_step_config_type* routine_step_config);

/**
 * @brief Set the STEP routine to run inverted
 */
void routine_step_inverted_run(routine_step_config_type* routine_step_config);

#endif // __MOTORS_ROUTINES_H__
