/* 
 * File:   ADC.h
 * Author: Saulius
 *
 * Created on Penktadienis, 2026, rugs?jis 18, 16.20
 */

#ifndef ADC_H
#define	ADC_H

#ifdef	__cplusplus
extern "C" {
#endif
    
typedef enum {
    JX_ch,
    JY_ch,
    SU_ch,            
    LU_ch,
    SI_ch,
    LI_ch,
    MCU_ch,
}ADC_CH_name_t;
    

typedef struct {
    ADC_CH_name_t ch_name;
    ADC_MUXPOS_t adc_channel;
    VREF_REFSEL_t reference;
    uint16_t result;
    uint16_t out;
} analog_t;

extern analog_t JX; //Joystick X
extern analog_t JY; //Joystick Y
extern analog_t SU; //Stepper Voltage
extern analog_t SI; //Stepper Current
extern analog_t LU; //Linear Voltage
extern analog_t LI; //Linear Current
extern analog_t MCU;

void ADC0_init(); //adc settings
void ADC0_read(analog_t *read_device);
void ADC_read_joystick_XY(); //read all analog voltage channels
void ADC_read_stepper_UI();
void ADC_read_linear_UI();

#ifdef	__cplusplus
}
#endif

#endif	/* ADC_H */

