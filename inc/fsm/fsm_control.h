/**
 * @file fsm_control.h
 *
 * @brief Motors control Finite State Machine related
 */

#ifndef __FSM_CONTROL_H__
#define __FSM_CONTROL_H__

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

/*****************************************
 * DEFINES
 *****************************************/

typedef enum {
    CONTROL_IDLE,
    CONTROL_INIT_MOVE,
    CONTROL_SEARCH,
    CONTROL_SIDE,
    CONTROL_SIDE_LOST,
    CONTROL_FOLLOW,
    CONTROL_ATTACK,
    CONTROL_FRONT_LINE,
    CONTROL_RC,
    CONTROL_TEST
} fsm_control_state_type;

/*****************************************
 * HIGH LEVEL MODULES
 *****************************************/

/**
 * @brief get fsm control current state
 */
fsm_control_state_type fsm_control_get_state_current();

/**
 * @brief get fsm control previous state
 */
fsm_control_state_type fsm_control_get_state_previous();

/**
 * @brief get if fsm control is in TEST
 */
bool fsm_control_get_test_mode();

/**
 * @brief init robot motors control state machine
 */
void fsm_control_init();

/**
 * @brief stop robot motors control state machine
 */
void fsm_control_stop();

/**
 * @brief defines action within each state in control state machine
 */
void fsm_control_state_running();

/**
 * @brief defines action within each state in control state machine
 */
void fsm_control_state_init(fsm_control_state_type next_state);

/**
 * @brief set the control state machine event transitions handler
 */
void fsm_control_transition();

/**
 * @brief set the control state machine to run
 */
void fsm_control_run();

/*****************************************
 *
 *****************************************/

/**
 * @brief get if state is enabled
 */
bool fsm_control_get_enabled_state(fsm_control_state_type state);

/**
 * @brief set enable all control states
 */
void fsm_control_set_enable_all_states();

/**
 * @brief set disable a control state for test purposes
 */
void fsm_control_set_disable_state(fsm_control_state_type state);

#endif // __FSM_CONTROL_H__
