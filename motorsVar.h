/* 
 * File:   motorsVar.h
 * Author: Saulius
 *
 * Created on Tre?iadienis, 2026, lapkritis 18, 20.24
 */

#ifndef MOTORSVAR_H
#define	MOTORSVAR_H

#include "motors.h"

#ifdef	__cplusplus
extern "C" {
#endif

both_motor_t stepper = {
    .type = MOTOR_STEPPER,
    .wait_time = 300, //200ms at least according to datasheet
    .enstate = EN_SET,
    .dirstate = DIR_SET,
    .TrackerState = T_SLEEP,
    .JoysticAxis = &Joystick.X_Axis,

    .port = &PORTF,
    .enable_pin = PIN1_bm,
    .direction_pin = PIN3_bm,
    
    .callbacks = {
        .init = Stepper_init,
        .enable = Stepper_Enable,
        .disable = Stepper_Disable,
        .dir_forward = Stepper_Set_Dir_F,
        .dir_backward = Stepper_Set_Dir_B,
        .run = Stepper_Run,
        .stop = Stepper_Stop,
        .read_error = Read_Stepper_ALM, //not used but still i keep it
        .read_position = Read_Stepper_PEND, //not used but still i keep it
        .timer_set = TCB2_ON, //use partial real ms timer
        .time_checker = TCB2_Checker,
        .time_stop = TCB2_OFF,
        .read_UI = ADC_read_stepper_UI
    },

    .init = false, //not initialized
    .enabled = false, //not enabled
    .dir_last = FORWARD, //previous direction is...
    .run = false //not running
    
};

both_motor_t linear = {
    .type = MOTOR_LINEAR,
    .wait_time = 5000, //5ms
    .enstate = EN_SET,
    .dirstate = DIR_SET,
    .TrackerState = T_SLEEP,
    .JoysticAxis = &Joystick.Y_Axis,
    
    .port = &PORTD,
    .enable_pin = PIN2_bm,
    .direction_pin = PIN5_bm,
    
    .callbacks = {
        .init = Linear_init,
        .enable = Linear_Enable,
        .disable = Linear_Disable,
        .dir_forward = Linear_Set_Dir_F,
        .dir_backward = Linear_Set_Dir_B,              
        .run = Linear_Run,
        .stop = Linear_Stop,
        .read_error = Read_LinearMotor_EF, //not used but still i keep it
        .read_position = NULL, //no position reaching flag function for linear
        .timer_set = TCB1_ON, //use us timer
        .time_checker = TCB1_Checker,
        .time_stop = TCB1_OFF,
        .read_UI = ADC_read_linear_UI
    },

    .init = false,
    .enabled = false,
    .dir_last = FORWARD,
    .run = false
            
};


#ifdef	__cplusplus
}
#endif

#endif	/* MOTORSVAR_H */

