/**
 * @file fsm_flag.c
 *
 * @brief Flag control Finite State Machine related
 */

#include "fsm_flag.h"
#include "fsm_main.h"
#include "fsm_control.h"

#include "control_strategies.h"

#include "flag.h"

#include "mcu.h"
#include "servo_motor.h"

/*****************************************
 * DEFINES
 *****************************************/
#define FLAG_COMMAND_TIME (5000)

/*****************************************
 * GLOBAL VARIABLES
 *****************************************/

// FSM_FLAG VARIABLES
fsm_flag_state_type fsm_flag_state_current;
fsm_flag_state_type fsm_flag_state_previous;

// bool fsm_flag_transition_enabled;
bool fsm_flag_drop_flag;
bool fsm_flag_direction; // direction of flag -> 0: RIGHT; 1:LEFT
uint32_t fsm_flag_state_timer;

// FSM_MAIN VARIABLES
// extern fsm_main_state_type fsm_main_state_current;
// extern uint8_t strategy_1, strategy_2;

// FSM_CONTROL VARIABLES
// extern fsm_control_state_type fsm_control_state_current;

/*****************************************
 * HIGH LEVEL MODULES
 *****************************************/

fsm_flag_state_type fsm_flag_get_state_current() {
    return fsm_flag_state_current;
}

fsm_flag_state_type fsm_flag_get_state_previous() {
    return fsm_flag_state_previous;
}

void fsm_flag_set_drop_flag() {
    fsm_flag_drop_flag = TRUE;
}

void fsm_flag_init() {
    fsm_flag_drop_flag = FALSE;
    fsm_flag_state_init(FLAG_CENTER);
}

void fsm_flag_stop() {
    flag_set_center();
    fsm_flag_state_current = -1;
}

void fsm_flag_state_running() {
    switch (fsm_flag_state_current) {
        case FLAG_CENTER:

            // if (get_timer(fsm_flag_state_timer) <= FLAG_COMMAND_TIME) {
            flag_set_center();

            // break;
            // }

            break;

        case FLAG_RIGHT:

            if (get_timer(fsm_flag_state_timer) <= FLAG_COMMAND_TIME) {
                flag_set_right();
                break;
            }

            // else {
            // flag_set_center();
            // break;
            // }

            break;

        case FLAG_LEFT:

            if (get_timer(fsm_flag_state_timer) <= FLAG_COMMAND_TIME) {
                flag_set_left();
                break;
            }

            // else {
            // flag_set_center();
            // break;
            // }

            break;

        case FLAG_BOTH:

            // DROP LEFT
            if (fsm_flag_get_state_previous() == FLAG_RIGHT) {
                if (get_timer(fsm_flag_state_timer) <= FLAG_COMMAND_TIME) {
                    flag_set_left();
                    break;
                }

                // else {
                // flag_set_center();
                // break;
                // }
            }

            // DROP RIGHT
            else if (fsm_flag_get_state_previous() == FLAG_LEFT) {
                if (get_timer(fsm_flag_state_timer) <= FLAG_COMMAND_TIME) {
                    flag_set_right();
                    break;
                }

                // else {
                // flag_set_center();
                // break;
                // }
            }

            break;

        default:
            break;
    }
}

void fsm_flag_state_init(fsm_flag_state_type next_state) {
    fsm_flag_state_previous = fsm_flag_state_current;
    reset_timer(fsm_flag_state_timer);

    switch (next_state) {
        case FLAG_CENTER:
            fsm_flag_state_current = FLAG_CENTER;
            flag_set_center();

            fsm_flag_drop_flag = FALSE;
            break;

        case FLAG_RIGHT:
            fsm_flag_state_current = FLAG_RIGHT;
            flag_set_right();

            fsm_flag_drop_flag = FALSE;
            break;

        case FLAG_LEFT:
            fsm_flag_state_current = FLAG_LEFT;
            flag_set_left();

            fsm_flag_drop_flag = FALSE;
            break;

        case FLAG_BOTH:
            fsm_flag_state_current = FLAG_BOTH;

            // DROP LEFT
            if (fsm_flag_get_state_previous() == FLAG_RIGHT) {
                flag_set_left();
            }

            // DROP RIGHT
            else if (fsm_flag_get_state_previous() == FLAG_LEFT) {
                flag_set_right();
            }

            fsm_flag_drop_flag = FALSE;
            break;

        default:
            break;
    }
}

void fsm_flag_transition() {
    switch (fsm_flag_state_current) {
        case FLAG_CENTER:

            // Transition only if MAIN_RUNNING
            if (fsm_main_get_state_current() != MAIN_RUNNING) {
                break;
            }

            // Check if DROP FLAG
            if (fsm_flag_drop_flag == TRUE) {
                uint8_t strategy;

                // If TEST
                if (fsm_control_get_test_mode() == TRUE) {
                    strategy = strategy_test_get_test_strategy();
                }

                // Not Test -> STANDARD
                else {
                    strategy = fms_main_get_strategy();
                }

                if ((strategy % 2) == 0) {
                    fsm_flag_state_init(FLAG_RIGHT);
                    break;
                } else if ((strategy % 2) == 1) {
                    fsm_flag_state_init(FLAG_LEFT);
                    break;
                }
            }

            break;

        case FLAG_RIGHT:

            // Transition only if MAIN_RUNNING
            if (fsm_main_get_state_current() != MAIN_RUNNING) {
                break;
            }

            // Check if DROP FLAG -> OTHER FLAG
            if (fsm_flag_drop_flag == TRUE) {
                fsm_flag_state_init(FLAG_BOTH);
                break;
            }

            break;

        case FLAG_LEFT:

            // Transition only if MAIN_RUNNING
            if (fsm_main_get_state_current() != MAIN_RUNNING) {
                break;
            }

            // Check if DROP FLAG -> OTHER FLAG
            if (fsm_flag_drop_flag == TRUE) {
                fsm_flag_state_init(FLAG_BOTH);
                break;
            }

            break;

        case FLAG_BOTH:
            break;

        default:
            break;
    }
}

void fsm_flag_run() {
    // RUN Current State
    fsm_flag_state_running();

    // Check TRANSITIONS
    fsm_flag_transition();
}
