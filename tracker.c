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
    switch(tracker.State){
        case T_ENABLE:
            motor->callbacks.enable(); //in both mode is the same
            tracker.State = T_DIR_PREP;
        break;
        case T_DIR_PREP:
            if(!Joystick.ModeSelect){ //auto mode
                if(below_wakeup_threshold(motor->type)) motor->callbacks.dir_forward();                   
                else if(above_wakeup_threshold(motor->type)) motor->callbacks.dir_backward();                   
            }
            else{ //manual mode
                int16_t joystick = (motor->type == MOTOR_STEPPER) ? Joystick.X_Axis : Joystick.Y_Axis;//for direction forward use stepper >0 (X) and linear >0 (Y), backward <0(X) and <0(Y)
                if(joystick > 0) motor->callbacks.dir_forward();                   
                else if(joystick < 0) motor->callbacks.dir_backward();                   
            }
            tracker.State = T_SPIN;
        break;
        case T_SPIN:
            if(!Joystick.ModeSelect || ((Joystick.X_Axis != 0 || Joystick.Y_Axis != 0) && !az_error() && !el_error())){//in auto mode spin or if joystick axis is not 0 and no errors in manual mode
                motor->callbacks.run();
                motor->callbacks.read_UI();
            }
            tracker.State = T_STOP;
        break;
        case T_STOP:
            motor->callbacks.stop();
            if(!Joystick.ModeSelect){ //auto mode
                UART_Receive(&top_controller); //read sensors data
                if(error_found() || within_tolerance(motor->type)) tracker.State = T_DISABLE; //if errors or target reched +- allowable tolerance                  
                else tracker.State = T_DIR_PREP;                   
            }
            else tracker.State = T_DISABLE;//manual mode
        break;
        case T_DISABLE:
            motor->callbacks.disable(); //disable driver           
            if(!Joystick.ModeSelect) SendAnswerToWeatherStation(); //in auto mode send raport to weather station          
            tracker.State = T_SLEEP;
        break;
        case T_SLEEP:
            if(!Joystick.ModeSelect) UART_Receive(&weather_station);//auto mode additionally reads weather station                          
            UART_Receive(&top_controller); //in auto and manual read top controller         
            ADC_read_joystick_XY(); //read xy (wake up from sleep in auto mode and controll in manual mode)
            LatchSwitcher();
            motor->callbacks.read_UI();
            show_window();
            if(!Joystick.ModeSelect){ //if auto mode
                if(should_wake_up(motor->type) && !error_found() && !target_out_of_range(motor->type)){ //check if ready to wake up and no errors
                    tracker.State = T_ENABLE;
                }
            }
            else tracker.State = T_ENABLE; //in manual enable
        break;
    }
}
