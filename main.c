/*
 * File:   main.c
 * Author: Saulius
 *
 * Created on Antradienis, 2026, lapkritis 17, 22.47
 */


#include "settings.h"
#include "MCU_Config.h"

int main(void) {
    CLOCK_INHF_clock_init();
    GPIO_init();
    ADC0_init(); //SU, SI, LU, LI JX, JY, MCU voltage
    USART0_init(); //for RS485 weather station
    USART1_init(); //for top controller USART
    I2C_init();  //for lcd screen 128x64 ssd1306
    
    TCB0_init(); //initiate us timer module (I2c timeout)
    TCB1_init(); //linear motor time delay
    TCB2_init(); //stepper motor delay
    wait_TC_boot(); //give time for top controller to boot
    
    screen_init();   
    screen_clear();    
    
    stepper.callbacks.init();
    linear.callbacks.init();

    while (1) {

        
        if(stepper.TrackerState == T_SLEEP && linear.TrackerState == T_SLEEP){ // if only both motors are in sleep mode
            if(!Joystick.ModeSelect) 
                    UART_Receive(&weather_station);//auto mode additionally reads weather station     
            ADC_read_joystick_XY(); //read xy (wake up from sleep in auto mode and controll in manual mode)
            LatchSwitcher();
            UART_Receive(&top_controller); //in auto and manual read top controller  
            show_window();
        }
        
        tracker_control(&stepper);
        tracker_control(&linear);        

    }
}
