/**
 * @file main.c
 *
 * @brief Main function
 */

#include "fsm_main.h"
#include "test.h"

#include "mcu.h"
#include "line_sensors.h"

/*****************************************
 * DEFINES
 *****************************************/

#define MAIN_TEST_MODE (FALSE)
#define MAIN_TEST_CODE (19)

/*****************************************
 * GLOBAL VARIABLES
 *****************************************/

bool main_test_mode = MAIN_TEST_MODE;
uint32_t main_test_code = MAIN_TEST_CODE;

/*****************************************
 * MAIN LOOP
 *****************************************/

int main(void) {
    // INIT modules
    mcu_init();
    adc_init();
    motors_init();
    servo_motor_init();
    infrared_receiver_init();
    line_sensors_read_enable();

    // BASIC TEST MODE
    if (main_test_mode == TRUE) {
        for (;;) {
            test_run(main_test_code);
        }
    }

    // Init FSM MAIN
    fsm_main_init();

    // MAIN LOOP
    for (;;) {
        // FSM MAIN RUN
        fsm_main_run();
    }
}
