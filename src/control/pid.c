/**
 * @file pid.c
 *
 * @brief PID related
 */

#include "pid.h"

#include "mcu.h"

/*****************************************
 * HIGH LEVEL MODULES
 *****************************************/

/*****************
 * PID
 *****************/

void pid_reset(pid_config_type* pid, float sp, float kp, float ki, float kd, float limMax, float limMin) {
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;

    pid->sp = sp;

    pid->limMax = limMax;
    pid->limMin = limMin;

    pid->error_buffer_pointer = 0;

    for (uint16_t i = 0; i < PID_ERROR_BUFFER_SIZE; i++) {
        pid->error_buffer[i] = 0;
    }
}

float pid_update(pid_config_type* pid, float pv) {
    float mv;
    float current_error;

    // Compute current error: PV - SP
    current_error = pv - pid->sp;

    // Last Errors Sum
    float last_errors_sum = 0;

    for (int i = 0; i < (PID_ERROR_BUFFER_SIZE); i++) {
        last_errors_sum +=
            pid->error_buffer[(PID_ERROR_BUFFER_SIZE + pid->error_buffer_pointer - i) % PID_ERROR_BUFFER_SIZE];
    }

    // Proportional Term
    pid->proportional = (last_errors_sum + current_error) / (PID_ERROR_BUFFER_SIZE + 1);

    // Derivative Term
    pid->derivative = current_error - (last_errors_sum / PID_ERROR_BUFFER_SIZE);

    // Integral Term - Sum of Errors
    pid->integral += current_error;

    // Anti-Windup
    if (pid->integral > pid->limMax) {
        pid->integral = pid->limMax;
    } else if (pid->integral < pid->limMin) {
        pid->integral = pid->limMin;
    }

    // Compute output
    mv = pid->kp * pid->proportional + pid->ki * pid->integral + pid->kd * pid->derivative;

    if (mv > pid->limMax) {
        mv = pid->limMax;
    } else if (mv < pid->limMin) {
        mv = pid->limMin;
    }

    // Next pointer
    pid->error_buffer[pid->error_buffer_pointer] = current_error;
    pid->error_buffer_pointer = (pid->error_buffer_pointer + 1) % PID_ERROR_BUFFER_SIZE;

    return mv;
}
