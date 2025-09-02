/**
 * @file motors_routines.c
 *
 * @brief motors general routines related
 */

#include "motors_routines.h"

#include "mcu.h"
#include "motors.h"
#include "distance_sensors.h"

/*****************************************
 * DEFINES
 *****************************************/

// GENERAL DEFINES
#define MAX_SPEED (100)

/*****************************************
 * PRIVATE VARIABLES
 *****************************************/

// STEP VARIABLES
// uint32_t step_timer;
// bool step_direction; // 0 -> BACK -  1 -> AHEAD
// uint8_t step_count;
// uint8_t step_cycles;

/*****************************************
 * HIGH LEVEL MODULES
 *****************************************/

/*****************
 * STEP ROUTINE
 *****************/

uint8_t routine_step_get_cycles(routine_step_config_type* routine_step_config) {
    return routine_step_config->step_cycles;
}

void routine_step_reset(routine_step_config_type* routine_step_config, uint32_t step_speed, uint32_t step_wait_time,
                        uint32_t step_move_time, uint32_t step_ahead_count_max, uint32_t step_back_count_max) {
    reset_timer(routine_step_config->step_timer);
    routine_step_config->step_count = 0;
    routine_step_config->step_cycles = 0;

    routine_step_config->step_speed = step_speed;

    routine_step_config->step_wait_time = step_wait_time;
    routine_step_config->step_move_time = step_move_time;

    routine_step_config->step_ahead_count_max = step_ahead_count_max;
    routine_step_config->step_back_count_max = step_back_count_max;

    // First Direction is AHEAD
    if (routine_step_config->step_ahead_count_max > 0) {
        routine_step_config->step_direction = STEP_DIRECTION_AHEAD;
    }
}

void routine_step_run(routine_step_config_type* routine_step_config) {
    // Robot STOPPED
    if (get_timer(routine_step_config->step_timer) < routine_step_config->step_wait_time) {
        motors_control(0, 0);
    }
    // Robot STEP
    else if (get_timer(routine_step_config->step_timer) <
             routine_step_config->step_wait_time + routine_step_config->step_move_time) {
        // AHEAD
        if (routine_step_config->step_direction == STEP_DIRECTION_AHEAD) {
            motors_control(routine_step_config->step_speed, routine_step_config->step_speed);
        }
        // BACK
        else if (routine_step_config->step_direction == STEP_DIRECTION_BACK) {
            motors_control(-routine_step_config->step_speed, -routine_step_config->step_speed);
        }
        // ERROR -> Reinforce Ahead Step
        else {
            motors_control(routine_step_config->step_speed, routine_step_config->step_speed);
        }
    }
    // NEXT Step
    else {
        motors_control(0, 0);
        routine_step_config->step_count++;

        // Handling Max Count and Switch Direction
        // AHEAD
        if ((routine_step_config->step_direction == STEP_DIRECTION_AHEAD)) {
            // Check Ahead Count Max
            if ((routine_step_config->step_count >= routine_step_config->step_ahead_count_max)) {
                // Reset Count
                routine_step_config->step_count = 0;

                // If BACK enabled -> Switch Direction
                if (routine_step_config->step_back_count_max > 0) {
                    routine_step_config->step_direction = STEP_DIRECTION_BACK;
                }
                // If BACK Not enabled -> End of Cycle
                else {
                    // Reset Cycle
                    routine_step_config->step_cycles++;
                }
            }
        }
        // BACK
        else if ((routine_step_config->step_direction == STEP_DIRECTION_BACK)) {
            // Check Ahead Count Max
            if ((routine_step_config->step_count >= routine_step_config->step_back_count_max)) {
                // Reset Count
                routine_step_config->step_count = 0;

                // If AHEAD enabled -> Switch Direction
                if (routine_step_config->step_ahead_count_max > 0) {
                    routine_step_config->step_direction = STEP_DIRECTION_AHEAD;
                }

                // BACK is End of Cycle Anyway
                routine_step_config->step_cycles++;
            }
        }
        // ERROR
        else {
            // Reset Count
            routine_step_config->step_count = 0;

            // Reset Cycle
            routine_step_config->step_cycles++;
        }

        reset_timer(routine_step_config->step_timer);
    }
}

void routine_step_inverted_run(routine_step_config_type* routine_step_config) {
    // Robot STEP
    if (get_timer(routine_step_config->step_timer) < routine_step_config->step_move_time) {
        // AHEAD
        if (routine_step_config->step_direction == STEP_DIRECTION_AHEAD) {
            motors_control(routine_step_config->step_speed, routine_step_config->step_speed);
        }
        // BACK
        else if (routine_step_config->step_direction == STEP_DIRECTION_BACK) {
            motors_control(-routine_step_config->step_speed, -routine_step_config->step_speed);
        }
        // ERROR -> Reinforce Ahead Step
        else {
            motors_control(routine_step_config->step_speed, routine_step_config->step_speed);
        }
    }
    // Robot STOPPED
    else if (get_timer(routine_step_config->step_timer) <
             routine_step_config->step_wait_time + routine_step_config->step_move_time) {
        motors_control(0, 0);
    }
    // NEXT Step
    else {
        motors_control(0, 0);
        routine_step_config->step_count++;

        // Handling Max Count and Switch Direction
        // AHEAD
        if ((routine_step_config->step_direction == STEP_DIRECTION_AHEAD)) {
            // Check Ahead Count Max
            if ((routine_step_config->step_count >= routine_step_config->step_ahead_count_max)) {
                // Reset Count
                routine_step_config->step_count = 0;

                // If BACK enabled -> Switch Direction
                if (routine_step_config->step_back_count_max > 0) {
                    routine_step_config->step_direction = STEP_DIRECTION_BACK;
                }
                // If BACK Not enabled -> End of Cycle
                else {
                    // Reset Cycle
                    routine_step_config->step_cycles++;
                }
            }
        }
        // BACK
        else if ((routine_step_config->step_direction == STEP_DIRECTION_BACK)) {
            // Check Ahead Count Max
            if ((routine_step_config->step_count >= routine_step_config->step_back_count_max)) {
                // Reset Count
                routine_step_config->step_count = 0;

                // If AHEAD enabled -> Switch Direction
                if (routine_step_config->step_ahead_count_max > 0) {
                    routine_step_config->step_direction = STEP_DIRECTION_AHEAD;
                }

                // BACK is End of Cycle Anyway
                routine_step_config->step_cycles++;
            }
        }
        // ERROR
        else {
            // Reset Count
            routine_step_config->step_count = 0;

            // Reset Cycle
            routine_step_config->step_cycles++;
        }

        reset_timer(routine_step_config->step_timer);
    }
}
