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
    ADC0_init();
    USART0_init();
    USART1_init();
    I2C_init();  
    
    TCB0_init(); //initiate us timer module (I2c timeout)
    TCB1_init(); 
    TCB2_init();
    
    wait_TC_boot(); //give time for top controller to boot
    
    screen_init();   
    screen_clear();    
    
    stepper.callbacks.init();
    linear.callbacks.init();


    while (1) {
        tracker_control(&stepper);
        tracker_control(&linear);
    }
}
