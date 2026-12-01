/* 
 * File:   timers.h
 * Author: Saulius
 *
 * Created on Ketvirtadienis, 2026, lapkritis 19, 20.44
 */

#ifndef TIMERS_H
#define	TIMERS_H

#ifdef	__cplusplus
extern "C" {
#endif
    
typedef struct{
    uint16_t set_value;
    uint16_t mili_seconds_ticks;
}dummy_timer_t;    

extern dummy_timer_t TCB2_ms;
    
void TCA0_init();
void TCA0_init_linear_PWM(uint16_t freq_hz, uint8_t duty_percent);

void TCB0_init();//us timer for I2C LCD screen
void TCB0_ON(uint16_t period_ms);
void TCB0_OFF();
bool TCB0_Checker();

void TCB1_init(); 
void TCB1_ON(uint16_t period_us);
void TCB1_OFF();
bool TCB1_Checker();

void TCD0_init_stepper_PWM(uint32_t freq_hz, uint8_t duty_percent);

void RTC_ON(uint16_t period_ms); //WS, TC, SM, LM timer for ms
bool RTC_Checker();
void RTC_OFF();

void wait_TC_boot();

void TCB2_init(); 
void TCB2_ON(uint16_t period_ms);
void TCB2_OFF();
bool TCB2_Checker();

#ifdef	__cplusplus
}
#endif

#endif	/* TIMERS_H */

