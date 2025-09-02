/**
 * @file fsm_control.c
 *
 * @brief Motors control Finite State Machine related
 */

#include "fsm_control.h"
#include "fsm_flag.h"
#include "fsm_main.h"
#include "control_strategies.h"

#include "opponent.h"
#include "line.h"

#include "mcu.h"
#include "motors.h"
#include "distance_sensors.h"
#include "line_sensors.h"
#include "led.h"

/*****************************************
 * DEFINES
 *****************************************/

/*****************************************
 * GLOBAL VARIABLES
 *****************************************/

// FSM_CONTROL VARIABLES
fsm_control_state_type fsm_control_state_current;
fsm_control_state_type fsm_control_state_previous;
uint32_t fsm_control_state_timer;
bool fsm_control_test_mode = FALSE;

// STATE ENABLING VARIABLES
// used to enable or disable when strategy TEST is set
bool fsm_control_init_move_enabled = TRUE;
bool fsm_control_search_enabled = TRUE;
bool fsm_control_side_enabled = TRUE;
bool fsm_control_side_lost_enabled = TRUE;
bool fsm_control_follow_enabled = TRUE;
bool fsm_control_attack_enabled = TRUE;
bool fsm_control_front_line_enabled = TRUE;

/*****************************************
 * HIGH LEVEL MODULES
 *****************************************/

fsm_control_state_type fsm_control_get_state_current() {
    return fsm_control_state_current;
}

fsm_control_state_type fsm_control_get_state_previous() {
    return fsm_control_state_previous;
}

bool fsm_control_get_test_mode() {
    return fsm_control_test_mode;
}

void fsm_control_init() {
    // Reset Feedback
    opponent_watch_status_reset();
    opponent_attack_status_reset();

    // Strategy Codes
    uint8_t strategy = fms_main_get_strategy();

    // Check If Strategy is RC
    if ((strategy == 87) || (strategy == 88)) {
        fsm_control_test_mode = FALSE;
        fsm_control_state_init(CONTROL_RC);
    }

    // Check If Strategy is CONTROL TEST
    else if (strategy > 80) {
        fsm_control_test_mode = TRUE;
        fsm_control_state_init(CONTROL_TEST);
    }

    // Standard Strategies -> INIT_MOVE
    else {
        fsm_control_test_mode = FALSE;

        fsm_flag_set_drop_flag();               // Enable first flag transition
        strategy_set_search_routine_standard(); // Set search standard routine

        fsm_control_set_enable_all_states();
        fsm_control_state_init(CONTROL_INIT_MOVE);
    }
}

void fsm_control_stop() {
    fsm_control_state_current = CONTROL_IDLE;
    motors_control(0, 0);
}

void fsm_control_state_running() {
    switch (fsm_control_state_current) {
        case CONTROL_IDLE:
            motors_control(0, 0);

            // led_control(LED_1, LED_SET);
            // led_control(LED_2, LED_SET);
            break;

        case CONTROL_INIT_MOVE:
            strategy_init_move_run();

            // led_control(LED_1, LED_SET);
            // led_control(LED_2, LED_SET);
            break;

        case CONTROL_SEARCH:
            strategy_search_run();

            // led_control(LED_1, LED_SET);
            // led_control(LED_2, LED_SET);
            break;

        case CONTROL_SIDE:
            strategy_side_run();

            // led_control(LED_1, LED_SET);
            // led_control(LED_2, LED_SET);
            break;

        case CONTROL_SIDE_LOST:

            // strategy_side_lost_run();
            break;

        case CONTROL_FOLLOW:
            strategy_follow_run();

            // led_control(LED_1, LED_SET);
            // led_control(LED_2, LED_RESET);
            break;

        case CONTROL_ATTACK:
            strategy_attack_run();

            // led_control(LED_1, LED_SET);
            // led_control(LED_2, LED_RESET);
            break;

        case CONTROL_FRONT_LINE:
            strategy_front_line_run();

            // led_control(LED_1, LED_SET);
            // led_control(LED_2, LED_SET);
            break;

        case CONTROL_RC:
            break;

        case CONTROL_TEST:
            strategy_test_run();
            break;

        default:
            break;
    }
}

void fsm_control_state_init(fsm_control_state_type next_state) {
    // Check CONTROL TEST and State Enabled -> If NOT Return
    if ((fsm_control_get_test_mode() == TRUE) && (fsm_control_get_enabled_state(next_state) == FALSE)) {
        return;
    }

    // Assign Previous State
    fsm_control_state_previous = fsm_control_state_current;

    // Init State
    switch (next_state) {
        case CONTROL_IDLE:
            motors_control(0, 0);
            break;

        case CONTROL_INIT_MOVE:
            fsm_control_state_current = CONTROL_INIT_MOVE;
            strategy_init_move_init();
            break;

        case CONTROL_SEARCH:
            fsm_control_state_current = CONTROL_SEARCH;
            strategy_search_init();
            break;

        case CONTROL_SIDE:
            fsm_control_state_current = CONTROL_SIDE;
            strategy_side_init();
            break;

        case CONTROL_SIDE_LOST:
            fsm_control_state_current = CONTROL_SIDE_LOST;
            strategy_side_lost_init();
            break;

        case CONTROL_FOLLOW:
            fsm_control_state_current = CONTROL_FOLLOW;
            strategy_follow_init();
            break;

        case CONTROL_ATTACK:
            fsm_control_state_current = CONTROL_ATTACK;
            strategy_attack_init();
            break;

        case CONTROL_FRONT_LINE:
            fsm_control_state_current = CONTROL_FRONT_LINE;
            strategy_front_line_init();
            break;

        case CONTROL_RC:
            fsm_control_state_current = CONTROL_RC;
            break;

        case CONTROL_TEST:
            fsm_control_state_current = CONTROL_TEST;
            strategy_test_init();
            break;

        default:
            fsm_control_state_current = CONTROL_SEARCH;
            strategy_search_init();
            break;
    }
}

void fsm_control_transition() {
    switch (fsm_control_state_current) {
        case CONTROL_IDLE:
            break;

        case CONTROL_INIT_MOVE:

            // -> FRONT_LINE
            if (frontal_any_on_line() == TRUE) {
                fsm_control_state_init(CONTROL_FRONT_LINE);
                break;
            }

            // Transition must be ENABLED for this state
            if (strategy_get_transition_enabled() != TRUE) {
                break;
            }

            // -> ATTACK
            if (opponent_attack_status_get_current() == FEEDBACK_ATTACK_CENTER) {
                fsm_control_state_init(CONTROL_ATTACK);
                break;
            }

            // -> SIDE
            if ((opponent_watch_status_get_current() == FEEDBACK_WATCH_SIDE_LEFT) ||
                (opponent_watch_status_get_current() == FEEDBACK_WATCH_SIDE_RIGHT)) {
                fsm_control_state_init(CONTROL_SIDE);
                break;
            }

            // -> FOLLOW
            if (opponent_watch_status_get_current() == FEEDBACK_WATCH_FRONTAL) {
                fsm_control_state_init(CONTROL_FOLLOW);
                break;
            }

            // Done -> SEARCH
            if (strategy_get_done() == TRUE) {
                fsm_control_state_init(CONTROL_SEARCH);
                break;
            }

            break;

        case CONTROL_SEARCH:

            // -> FRONT_LINE
            if (frontal_any_on_line() == TRUE) {
                fsm_control_state_init(CONTROL_FRONT_LINE);
                break;
            }

            // -> ATTACK
            if (opponent_attack_status_get_current() == FEEDBACK_ATTACK_CENTER) {
                fsm_control_state_init(CONTROL_ATTACK);
                break;
            }

            // -> SIDE
            if ((opponent_watch_status_get_current() == FEEDBACK_WATCH_SIDE_LEFT) ||
                (opponent_watch_status_get_current() == FEEDBACK_WATCH_SIDE_RIGHT)) {
                fsm_control_state_init(CONTROL_SIDE);
                break;
            }

            // -> FOLLOW
            if (opponent_watch_status_get_current() == FEEDBACK_WATCH_FRONTAL) {
                fsm_control_state_init(CONTROL_FOLLOW);
                break;
            }

            break;

        case CONTROL_SIDE:

            // -> FRONT_LINE
            if (frontal_any_on_line() == TRUE) {
                fsm_control_state_init(CONTROL_FRONT_LINE);
                break;
            }

            // -> ATTACK
            if (opponent_attack_status_get_current() == FEEDBACK_ATTACK_CENTER) {
                fsm_control_state_init(CONTROL_ATTACK);
                break;
            }

            // -> FOLLOW
            if (opponent_watch_status_get_current() == FEEDBACK_WATCH_FRONTAL) {
                fsm_control_state_init(CONTROL_FOLLOW);
                break;
            }

            // -> SIDE LOST - Disabled
            // if (opponent_watch_status_get_current() == FEEDBACK_WATCH_HIDDEN) {
            // fsm_control_state_init(CONTROL_SIDE_LOST);
            // break;
            // }

            // -> SEARCH - While SIDE_LOST Disabled
            if (opponent_watch_status_get_current() == FEEDBACK_WATCH_HIDDEN) {
                fsm_control_state_init(CONTROL_SEARCH);
                break;
            }

            break;

        case CONTROL_SIDE_LOST:

            // Disabled -> SEARCH
            fsm_control_state_init(CONTROL_SEARCH);
            break;

            // -> FRONT_LINE
            // if (frontal_any_on_line() == TRUE) {
            // fsm_control_state_init(CONTROL_FRONT_LINE);
            // break;
            // }

            // -> ATTACK
            // if (opponent_attack_status_get_current() == FEEDBACK_ATTACK_CENTER) {
            // fsm_control_state_init(CONTROL_ATTACK);
            // break;
            // }

            // -> FOLLOW
            // if (opponent_watch_status_get_current() == FEEDBACK_WATCH_FRONTAL) {
            // fsm_control_state_init(CONTROL_FOLLOW);
            // break;
            // }

            // Done -> SEARCH
            // if (strategy_get_done() == TRUE) {
            // fsm_control_state_init(CONTROL_SEARCH);
            // break;
            // }

            break;

        case CONTROL_FOLLOW:

            // -> FRONT_LINE
            if (frontal_any_on_line() == TRUE) {
                fsm_control_state_init(CONTROL_FRONT_LINE);
                break;
            }

            // -> ATTACK
            if (opponent_attack_status_get_current() == FEEDBACK_ATTACK_CENTER) {
                fsm_control_state_init(CONTROL_ATTACK);
                break;
            }

            // -> SIDE
            if ((opponent_watch_status_get_current() == FEEDBACK_WATCH_SIDE_LEFT) ||
                (opponent_watch_status_get_current() == FEEDBACK_WATCH_SIDE_RIGHT)) {
                fsm_control_state_init(CONTROL_SIDE);
                break;
            }

            // -> SEARCH
            if (opponent_watch_status_get_current() == FEEDBACK_WATCH_HIDDEN) {
                fsm_control_state_init(CONTROL_SEARCH);
                break;
            }

            break;

        case CONTROL_ATTACK:

            // -> FRONT_LINE
            if (frontal_any_on_line() == TRUE) {
                fsm_control_state_init(CONTROL_FRONT_LINE);
                break;
            }

            // Keep ATTACK
            if (opponent_attack_status_get_current() != FEEDBACK_ATTACK_NOT) {
                break;
            }

            // -> SIDE
            if ((opponent_watch_status_get_current() == FEEDBACK_WATCH_SIDE_LEFT) ||
                (opponent_watch_status_get_current() == FEEDBACK_WATCH_SIDE_RIGHT)) {
                fsm_control_state_init(CONTROL_SIDE);
                break;
            }

            // -> FOLLOW
            if (opponent_watch_status_get_current() == FEEDBACK_WATCH_FRONTAL) {
                fsm_control_state_init(CONTROL_FOLLOW);
                break;
            }

            // -> SEARCH
            if (opponent_watch_status_get_current() == FEEDBACK_WATCH_HIDDEN) {
                fsm_control_state_init(CONTROL_SEARCH);
                break;
            }

            break;

        case CONTROL_FRONT_LINE:

            // Transition must be ENABLED for this state
            if (strategy_get_transition_enabled() != TRUE) {
                break;
            }

            // -> ATTACK
            if (opponent_attack_status_get_current() == FEEDBACK_ATTACK_CENTER) {
                fsm_control_state_init(CONTROL_ATTACK);
                break;
            }

            // -> SIDE
            if ((opponent_watch_status_get_current() == FEEDBACK_WATCH_SIDE_LEFT) ||
                (opponent_watch_status_get_current() == FEEDBACK_WATCH_SIDE_RIGHT)) {
                fsm_control_state_init(CONTROL_SIDE);
                break;
            }

            // -> FOLLOW
            if (opponent_watch_status_get_current() == FEEDBACK_WATCH_FRONTAL) {
                fsm_control_state_init(CONTROL_FOLLOW);
                break;
            }

            // Done -> SEARCH
            if (strategy_get_done() == TRUE) {
                fsm_control_state_init(CONTROL_SEARCH);
                break;
            }

            break;

        case CONTROL_RC:

            // Not Implemented Yet -> SEARCH
            fsm_control_state_init(CONTROL_SEARCH);
            break;

        case CONTROL_TEST:

            // Setup for TEST STATE is Done
            if (strategy_get_done() == TRUE) {
                fsm_control_state_type test_start_state = strategy_test_get_start_state();

                // Drop Flag and Init State
                fsm_flag_set_drop_flag();
                fsm_control_state_init(test_start_state);
                break;
            }

            break;

        default:

            // Unknow State -> SEARCH (assure movement)
            fsm_control_state_init(CONTROL_SEARCH);
            break;
    }
}

void fsm_control_run() {
    // RUN Current State
    fsm_control_state_running();

    // Update FEEDBACK Status
    opponent_watch_status_update();
    opponent_attack_status_update();

    // Check TRANSITIONS
    fsm_control_transition();
}

/*****************************************
 *
 *****************************************/

bool fsm_control_get_enabled_state(fsm_control_state_type state) {
    switch (state) {
        case CONTROL_INIT_MOVE:
            return fsm_control_init_move_enabled;

        case CONTROL_SEARCH:
            return fsm_control_search_enabled;

        case CONTROL_SIDE:
            return fsm_control_side_enabled;

        case CONTROL_SIDE_LOST:
            return fsm_control_side_lost_enabled;

        case CONTROL_FOLLOW:
            return fsm_control_follow_enabled;

        case CONTROL_ATTACK:
            return fsm_control_attack_enabled;

        case CONTROL_FRONT_LINE:
            return fsm_control_front_line_enabled;

        case CONTROL_RC:
            return TRUE;

        case CONTROL_TEST:
            return TRUE;

        default:
            return FALSE;
    }
}

void fsm_control_set_enable_all_states() {
    fsm_control_init_move_enabled = TRUE;
    fsm_control_search_enabled = TRUE;
    fsm_control_side_enabled = TRUE;
    fsm_control_side_lost_enabled = TRUE;
    fsm_control_follow_enabled = TRUE;
    fsm_control_attack_enabled = TRUE;
    fsm_control_front_line_enabled = TRUE;
}

void fsm_control_set_disable_state(fsm_control_state_type state) {
    switch (state) {
        case CONTROL_INIT_MOVE:
            fsm_control_init_move_enabled = FALSE;
            break;

        case CONTROL_SEARCH:
            fsm_control_search_enabled = FALSE;
            break;

        case CONTROL_SIDE:
            fsm_control_side_enabled = FALSE;
            break;

        case CONTROL_SIDE_LOST:
            fsm_control_side_lost_enabled = FALSE;
            break;

        case CONTROL_FOLLOW:
            fsm_control_follow_enabled = FALSE;
            break;

        case CONTROL_ATTACK:
            fsm_control_attack_enabled = FALSE;
            break;

        case CONTROL_FRONT_LINE:
            fsm_control_front_line_enabled = FALSE;
            break;

        case CONTROL_RC:
            break;

        case CONTROL_TEST:
            break;

        default:
            break;
    }
}
