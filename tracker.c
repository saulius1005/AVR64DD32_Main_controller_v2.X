#include "settings.h"
#include "trackerVar.h"

bool below_tolerance(MotorType_t type){
    return type == MOTOR_STEPPER ? (*tracker.CurrentAZ + POSITION_TOLERANCE < *tracker.TargetAZ) : (*tracker.CurrentEL + POSITION_TOLERANCE < *tracker.TargetEL); //reached lower position of allowed target
}

bool above_tolerance(MotorType_t type){
    return type == MOTOR_STEPPER ? (*tracker.CurrentAZ - POSITION_TOLERANCE > *tracker.TargetAZ) : (*tracker.CurrentEL - POSITION_TOLERANCE > *tracker.TargetEL); //reached top position of allowed target
}

bool within_tolerance(MotorType_t type){
    return below_tolerance(type) || above_tolerance(type);
}

bool below_wakeup_threshold(MotorType_t type){
    return type == MOTOR_STEPPER ? (*tracker.CurrentAZ + WAKEUP_THRESHOLD < *tracker.TargetAZ) : (*tracker.CurrentEL + WAKEUP_THRESHOLD < *tracker.TargetEL);//reached lower position need to move forward
}

bool above_wakeup_threshold(MotorType_t type){
    return type == MOTOR_STEPPER ? (*tracker.CurrentAZ - WAKEUP_THRESHOLD > *tracker.TargetAZ) : (*tracker.CurrentEL - WAKEUP_THRESHOLD > *tracker.TargetEL); //reached top position need to move backward
}

bool should_wake_up(MotorType_t type){    
    return below_wakeup_threshold(type) || above_wakeup_threshold(type); //target 40, BACKLASH 1, current 38, 39, 40, 41, 42: true, false, false, false, true
}

bool az_error(){//if az current sensor value reach max or min
    return (*tracker.CurrentAZ < MIN_AZIMUTH) || (*tracker.CurrentAZ > MAX_AZIMUTH);
}

bool el_error(){
    return (*tracker.CurrentEL < MIN_ELEVATION) || (*tracker.CurrentEL > MAX_ELEVATION);
}

bool error_found(){ //if any error it will return 1. If no errors return 0
    bool azerror = az_error();
    bool elerror = el_error();
    //only one error
    tracker.error_code = weather_station.status ? weather_station.status //0- all ok, ws 1-crc, 2-timeout | tc 3-crc, 4-timeout | 5-az min/max | 6-el min max | 7- not used for now
                   : top_controller.status ? top_controller.status + 2
                   : azerror ? 5
                   : elerror ? 6
                   : 0;
    return (weather_station.status != READY) || (top_controller.status != READY) || azerror || elerror;   
}

bool target_out_of_range(MotorType_t type){ //targeted outrange checking
    return type == MOTOR_STEPPER ? ( (*tracker.TargetAZ < MIN_AZIMUTH) || (*tracker.TargetAZ > MAX_AZIMUTH) ) : ( (*tracker.TargetEL < MIN_ELEVATION) || (*tracker.TargetEL > MAX_ELEVATION) );
}

void tracker_control(both_motor_t *motor){
    switch(motor->TrackerState){
        case T_ENABLE:
            motor->callbacks.enable(); //in both mode is the same
            if(motor->enabled) //only if module enabled continue
                motor->TrackerState = T_DIR_PREP;
        break;
        case T_DIR_PREP:
            if(!Joystick.ModeSelect){ //auto mode
                if(below_wakeup_threshold(motor->type)) motor->callbacks.dir_forward();                   
                else if(above_wakeup_threshold(motor->type)) motor->callbacks.dir_backward();                   
            }
            else{ //manual mode
                if(*motor->JoysticAxis > 0) motor->callbacks.dir_forward();                   
                else if(*motor->JoysticAxis < 0) motor->callbacks.dir_backward();                   
            }
            motor->TrackerState = T_SPIN;
        break;
        case T_SPIN:
               
                ADC_read_joystick_XY();            
            /*if(!Joystick.ModeSelect){//in auto mode spin or if joystick axis is not 0 and no errors in manual mode
                UART_Receive(&top_controller);// signals are generated no matter if it is timeout
                if(error_found() || within_tolerance(motor->type)) 
                tracker.State = T_STOP; //if errors or target reched +- allowable tolerance                  
                motor->callbacks.run();
                motor->callbacks.read_UI();
                if(Joystick.ModeSelect) 
                    motor->TrackerState = T_STOP; 
            }
            else*/ if(Joystick.ModeSelect /*&& !az_error() && !el_error() */){
                    LatchSwitcher(); //check if button was pressed when holding any of X or Y (better to use this option if exmpl as emergency stop, when analog stuck not in 0 position)
                    if(*motor->JoysticAxis != 0){
                        motor->callbacks.run();
                        motor->callbacks.read_UI();
                    }
                    if(*motor->JoysticAxis == 0 || !Joystick.ModeSelect) 
                        motor->TrackerState = T_STOP;                   
                }
            //tracker.State = T_STOP;
        break;
        case T_STOP:
            motor->callbacks.stop();
            motor->TrackerState = T_DISABLE;//manual mode
        break;
        case T_DISABLE:
            motor->callbacks.disable(); //disable driver           
            if(!Joystick.ModeSelect) SendAnswerToWeatherStation(); //in auto mode send raport to weather station          
            motor->TrackerState = T_SLEEP;
        break;
        case T_SLEEP:
            if(!Joystick.ModeSelect) 
                UART_Receive(&weather_station);//auto mode additionally reads weather station     
            //if(motor->type == MOTOR_STEPPER ? linear.TrackerState != T_ENABLE : stepper.TrackerState != T_ENABLE) //if other motor is not in tracker enabling state
                UART_Receive(&top_controller); //in auto and manual read top controller         
            ADC_read_joystick_XY(); //read xy (wake up from sleep in auto mode and controll in manual mode)
            LatchSwitcher();
            motor->callbacks.read_UI();
            show_window();
            if(!Joystick.ModeSelect){ //if auto mode
                if(should_wake_up(motor->type) && !error_found() && !target_out_of_range(motor->type)){ //check if ready to wake up and no errors
                    motor->TrackerState = T_ENABLE;
                }
            }
            else { // manual mode
                if(*motor->JoysticAxis < 0) //not enable if xy is at 0 position
                    motor->TrackerState = T_ENABLE; //in manual enable
            }
        break;
    }
}
