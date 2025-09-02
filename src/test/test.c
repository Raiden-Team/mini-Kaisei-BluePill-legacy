/**
 * @file test.h
 *
 * @brief Basic Tests related
 */

#include "test.h"

#include "mcu.h"
#include "led.h"
#include "infrared_receiver.h"
#include "motors.h"
#include "servo_motor.h"
#include "distance_sensors.h"
#include "line_sensors.h"

/*****************************************
 * DEFINES
 *****************************************/

 #define TEST_INITIAL_DELAY (3000)

/*****************************************
 * GLOBAL VARIABLES
 *****************************************/
uint32_t test_timer;

/*****************************************
 * HIGH LEVEL MODULES
 *****************************************/

/**
 * @brief run basic test
 */
void test_run(uint32_t test_code) {
    switch (test_code) {
        // CODE 0X -> LED
        case 1:
            led_control(LED_1, LED_TOGGLE);
            HAL_Delay(500);
            break;

        case 2:
            led_control(LED_2, LED_TOGGLE);
            HAL_Delay(500);
            break;

        // CODE 1X -> DISTANCE SENSORS
        case 11:

            if (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_SIDE) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(500);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(500);
            }

            break;

        case 12:

            if (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_WIDE) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        case 13:

            if (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_CENTER) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        case 14:

            if (watch_sensor_seeing(DIST_SENSOR_WATCH_LEFT_MID) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        case 15:

            if (attack_sensor_seeing() == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        case 16:

            if (watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_MID) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        case 17:

            if (watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_CENTER) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        case 18:

            if (watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_WIDE) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        case 19:

            if (watch_sensor_seeing(DIST_SENSOR_WATCH_RIGHT_SIDE) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        // CODE 2X -> MOTORS
        case 21:
            HAL_Delay(TEST_INITIAL_DELAY);

            // AHEAD
            for (;;) {
                if (get_timer(test_timer) <= 10000) {
                    motors_control(0, 50);
                } else if (get_timer(test_timer) <= 13000) {
                    motors_control(0, 0);
                } else if (get_timer(test_timer) <= 20000) {
                    motors_control(50, 0);
                } else if (get_timer(test_timer) <= 23000) {
                    motors_control(0, 0);
                } else if (get_timer(test_timer) <= 30000) {
                    motors_control(50, 50);
                } else {
                    motors_control(0, 0);
                }
            }

            break;

        case 22:

            // LEFT
            motors_control(-30, 30);
            break;

        case 23:

            // RIGHT
            motors_control(30, -30);
            break;

        case 24:

            // BACK
            motors_control(-30, -30);
            break;

        // CODE 3X -> LINE SENSOR
        case 31:

            if (line_sensor_on_line(LINE_SENSOR_FRONT_RIGHT) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        case 32:

            if (line_sensor_on_line(LINE_SENSOR_FRONT_LEFT) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        case 33:

            if (line_sensor_on_line(LINE_SENSOR_REAR_RIGHT) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        case 34:

            if (line_sensor_on_line(LINE_SENSOR_REAR_LEFT) == TRUE) {
                led_control(LED_2, LED_TOGGLE);
                led_control(LED_1, LED_RESET);
                HAL_Delay(50);
            } else {
                led_control(LED_1, LED_SET);
                HAL_Delay(50);
            }

            break;

        // CODE 4X -> IR SENSOR
        case 42:
            set_ir_read_edge_2bits();
            clean_ir_read_edge_2bits();
            clean_ir_read_edge_3bits();

            led_control(LED_1, LED_SET);
            led_control(LED_2, LED_RESET);

            uint8_t ir_2bits = get_ir_read_edge_2bits();

            // Value -> Blink
            if (ir_2bits != 0) {
                // Blink Sinalization
                for (int i = 0; i < ir_2bits; i++) {
                    led_control(LED_1, LED_RESET);
                    led_control(LED_2, LED_TOGGLE);
                    led_control(LED_2, LED_TOGGLE);
                    HAL_Delay(100);
                }

                HAL_Delay(1000);
            }

            break;

        case 43:
            set_ir_read_edge_3bits();
            clean_ir_read_edge_2bits();
            clean_ir_read_edge_3bits();

            led_control(LED_1, LED_SET);
            led_control(LED_2, LED_RESET);

            uint8_t ir_3bits = get_ir_read_edge_3bits();

            // Value -> Blink
            if (ir_3bits != 0) {
                // Blink Sinalization
                for (int i = 0; i < ir_3bits; i++) {
                    led_control(LED_1, LED_RESET);
                    led_control(LED_2, LED_TOGGLE);
                    led_control(LED_2, LED_TOGGLE);
                    HAL_Delay(100);
                }

                HAL_Delay(1000);
            }

            break;

        // CODE 5X -> SERVO MOTOR
        case 51:
            HAL_Delay(1000);
            servo_motor_control(760);

        default:
            break;
    }
}
