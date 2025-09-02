/**
 * @file fsm_main.c
 *
 * @brief Main Finite State Machine related
 */

#include "fsm_main.h"
#include "fsm_control.h"
#include "fsm_flag.h"

#include "mcu.h"
#include "led.h"
#include "infrared_receiver.h"
#include "motors.h"

/*****************************************
 * DEFINES
 *****************************************/
#define STOP_RESET_ENABLED (TRUE)

/*****************************************
 * GLOBAL VARIABLES
 *****************************************/

// FSM_MAIN VARIABLES
fsm_main_state_type fsm_main_state_current;
uint8_t strategy_1, strategy_2, strategy_3;
uint8_t startState = 0;
uint8_t strategy;
bool fsm_main_stop_reset_enabled = STOP_RESET_ENABLED;

/*****************************************
 * HIGH LEVEL MODULES
 *****************************************/

uint8_t fms_main_get_strategy() {
    return strategy;
}

uint8_t fms_main_get_strategy_3() {
    return strategy_3;
}

fsm_main_state_type fsm_main_get_state_current() {
    return fsm_main_state_current;
}

void fsm_main_init() {
    fsm_main_state_init(MAIN_WAIT_STRATEGY_1);
}

void fsm_main_state_running() {
    switch (fsm_main_state_current) {
        case MAIN_WAIT_STRATEGY_1:
            motors_control(0, 0);

            led_control(LED_1, LED_TOGGLE);
            HAL_Delay(100);
            break;

        case MAIN_WAIT_STRATEGY_2:
            motors_control(0, 0);

            led_control(LED_2, LED_TOGGLE);
            HAL_Delay(100);
            break;

        case MAIN_WAIT_STRATEGY_3:
            motors_control(0, 0);

            led_control(LED_1, LED_TOGGLE);
            led_control(LED_2, LED_TOGGLE);
            HAL_Delay(100);
            break;

        case MAIN_WAIT:
            motors_control(0, 0);

            led_control(LED_1, LED_TOGGLE);
            led_control(LED_2, LED_TOGGLE);
            HAL_Delay(500);
            break;

        case MAIN_SET:
            motors_control(0, 0);

            break;

        case MAIN_RUNNING:
            fsm_control_run();
            fsm_flag_run();
            break;

        case MAIN_STOPPED:
            fsm_control_stop();
            fsm_flag_stop();

            motors_control(0, 0);
            break;

        default:
            motors_control(0, 0);
            break;
    }
}

void fsm_main_state_init(fsm_main_state_type next_state) {
    switch (next_state) {
        case MAIN_WAIT_STRATEGY_1:
            set_ir_read_edge_3bits();
            clean_ir_read_edge_2bits();
            clean_ir_read_edge_3bits();
            strategy_1 = 0;
            strategy_2 = 0;
            strategy = 0;
            fsm_main_state_current = MAIN_WAIT_STRATEGY_1;

            // Init FSM FLAG
            fsm_flag_init();

            led_control(LED_1, LED_RESET);
            led_control(LED_2, LED_SET);
            break;

        case MAIN_WAIT_STRATEGY_2:
            clean_ir_read_edge_2bits();
            clean_ir_read_edge_3bits();
            fsm_main_state_current = MAIN_WAIT_STRATEGY_2;

            led_control(LED_1, LED_SET);
            led_control(LED_2, LED_RESET);
            break;

        case MAIN_WAIT_STRATEGY_3:
            clean_ir_read_edge_2bits();
            clean_ir_read_edge_3bits();
            fsm_main_state_current = MAIN_WAIT_STRATEGY_3;

            led_control(LED_1, LED_SET);
            led_control(LED_2, LED_SET);
            break;

        case MAIN_WAIT:
            set_ir_read_edge_2bits();
            clean_ir_read_edge_2bits();
            clean_ir_read_edge_3bits();
            fsm_main_state_current = MAIN_WAIT;

            // Init FSM FLAG
            fsm_flag_init();

            led_control(LED_1, LED_RESET);
            led_control(LED_2, LED_RESET);

            break;

        case MAIN_SET:
            clean_ir_read_edge_2bits();
            clean_ir_read_edge_3bits();
            fsm_main_state_current = MAIN_SET;

            // Blink Sinalization
            for (int i = 0; i < 3; i++) {
                led_control(LED_1, LED_TOGGLE);
                led_control(LED_2, LED_TOGGLE);
                HAL_Delay(20);
            }

            led_control(LED_1, LED_SET);
            led_control(LED_2, LED_RESET);

            break;

        case MAIN_RUNNING:
            clean_ir_read_edge_2bits();
            clean_ir_read_edge_3bits();
            fsm_main_state_current = MAIN_RUNNING;

            // Init FSM CONTROL
            fsm_control_init();

            led_control(LED_1, LED_SET);
            led_control(LED_2, LED_SET);
            break;

        case MAIN_STOPPED:
            clean_ir_read_edge_2bits();
            clean_ir_read_edge_3bits();
            fsm_main_state_current = MAIN_STOPPED;

            // Stop
            fsm_control_stop();
            fsm_flag_stop();

            led_control(LED_1, LED_RESET);
            led_control(LED_2, LED_SET);

            break;

        default:
            break;
    }
}

void fsm_main_transition() {
    uint8_t ir_2bits;
    uint8_t ir_3bits;

    switch (fsm_main_state_current) {
        case MAIN_WAIT_STRATEGY_1:
            ir_3bits = get_ir_read_edge_3bits();

            if (ir_3bits != 0) {
                strategy_1 = ir_3bits;
                HAL_Delay(2500); // Delay to WAIT_STRATEGY_2
                fsm_main_state_init(MAIN_WAIT_STRATEGY_2);
            }

            break;

        case MAIN_WAIT_STRATEGY_2:
            ir_3bits = get_ir_read_edge_3bits();

            if (ir_3bits != 0) {
                strategy_2 = ir_3bits;
                HAL_Delay(2500); // Delay to WAIT_STRATEGY_3

                // Set strategy code number
                strategy = strategy_1 * 10 + strategy_2;
                fsm_main_state_init(MAIN_WAIT_STRATEGY_3);
            }

            break;

        case MAIN_WAIT_STRATEGY_3:
            ir_3bits = get_ir_read_edge_3bits();

            if (ir_3bits != 0) {
                strategy_3 = ir_3bits;
                HAL_Delay(2500); // Delay to WAIT

                fsm_main_state_init(MAIN_WAIT);
            }

            break;

        case MAIN_WAIT:
            ir_2bits = get_ir_read_edge_2bits();

            if (ir_2bits == 1) {
                startState = ir_2bits;
                fsm_main_state_init(MAIN_SET);
            } else if (ir_2bits == 4) {
                startState = ir_2bits;
                clean_ir_read_edge_2bits();
                clean_ir_read_edge_3bits();
                HAL_Delay(2500); // Delay to WAIT_STRATEGY_1
                fsm_main_state_init(MAIN_WAIT_STRATEGY_1);
            }

            break;

        case MAIN_SET:
            ir_2bits = get_ir_read_edge_2bits();

            if (ir_2bits == 2) {
                startState = ir_2bits;
                fsm_main_state_init(MAIN_RUNNING);
            } else if (ir_2bits == 1) {
                startState = ir_2bits;
                fsm_main_state_init(MAIN_SET);
            } else if (ir_2bits == 4) {
                startState = ir_2bits;
                clean_ir_read_edge_2bits();
                clean_ir_read_edge_3bits();
                HAL_Delay(2500); // Delay to WAIT
                fsm_main_state_init(MAIN_WAIT);
            }

            break;

        case MAIN_RUNNING:
            ir_2bits = get_ir_read_edge_2bits();

            if (ir_2bits == 3) {
                startState = ir_2bits;
                fsm_main_state_init(MAIN_STOPPED);
            }

            break;

        case MAIN_STOPPED:
            ir_2bits = get_ir_read_edge_2bits();

            if ((fsm_main_stop_reset_enabled == TRUE) && (ir_2bits == 4)) {
                startState = ir_2bits;
                clean_ir_read_edge_2bits();
                clean_ir_read_edge_3bits();
                HAL_Delay(2500); // Delay to WAIT
                fsm_main_state_init(MAIN_WAIT);
            }

            break;

        default:
            fsm_main_state_init(MAIN_STOPPED);
            break;
    }
}

void fsm_main_run() {
    // RUN Current State
    fsm_main_state_running();

    // Check TRANSITIONS
    fsm_main_transition();
}
