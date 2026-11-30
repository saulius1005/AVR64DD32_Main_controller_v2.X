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
