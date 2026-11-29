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

bool az_error(){
    return (*tracker.CurrentAZ < MIN_AZIMUTH) || (*tracker.CurrentAZ > MAX_AZIMUTH);
}

bool el_error(){
    return (*tracker.CurrentEL < MIN_ELEVATION) || (*tracker.CurrentEL > MAX_ELEVATION);
}

bool error_found(){ //if any error it will return 1. If no errors return 0
    bool azerror = az_error();
    bool elerror = el_error();
    //only one error
    tracker.error_code = weather_station.status ? weather_station.status //0- all ok, ws 1-crc, 2-timeout | tp 3-crc, 4-timeout | 5-az min/max | 6-el min max | 7- not used for now
                   : top_controller.status ? top_controller.status + 2
                   : azerror ? 5
                   : elerror ? 6
                   : 0;
    return (weather_station.status != READY) || (top_controller.status != READY) || azerror || elerror;   
}

bool target_out_of_range(MotorType_t type){ //targeted outrange checking
    return type == MOTOR_STEPPER ? ( (*tracker.TargetAZ < MIN_AZIMUTH) || (*tracker.TargetAZ > MAX_AZIMUTH) ) : ( (*tracker.TargetEL < MIN_ELEVATION) || (*tracker.TargetEL > MAX_ELEVATION) );
}

void auto_tracker(both_motor_t *motor){
    switch(tracker.State){
        case T_ENABLE:
            motor->callbacks.enable(); //if already enabled it will be skiped
            tracker.State = T_DIR_PREP;
        break;
        case T_DIR_PREP:
            if (below_wakeup_threshold(motor->type))
                motor->callbacks.dir_forward(); //same. skip if not changed
            else if (above_wakeup_threshold(motor->type))
                motor->callbacks.dir_backward();
            tracker.State = T_SPIN;
        break;
        case T_SPIN:
            motor->callbacks.run(); //spin little
            motor->callbacks.read_UI();//meanwhile read voltage and current and send last known value before stop
            tracker.State = T_STOP;
        break;
        case T_STOP: //add dead time in actual spinning. Delay time depends if data from top controller received fast, how fast processed an so on
            motor->callbacks.stop(); //stop after spin                
            UART_Receive(&top_controller); // Read current position from top controller          
            if(error_found()) //if error occurs
               tracker.State = T_DISABLE; 
            if (within_tolerance(motor->type)){ //if target is reached +- tolerance
                tracker.State = T_DISABLE;
            }
            else
                tracker.State = T_DIR_PREP; //if not change direction accordingly
        break;
        case T_DISABLE:
            motor->callbacks.disable(); //disable driver
            SendAnswerToWeatherStation(); //send answer to weather station
            tracker.State = T_SLEEP; //go back to checking target and current positions
        break;        
        case T_SLEEP: //in sleep checking 
            
            UART_Receive(&weather_station);// Read target position from weather station
            UART_Receive(&top_controller);// Read current position from top controller

            ADC_read_joystick_XY(); //Reading Joystick
            LatchSwitcher(); //Reading Joystick button if selected auto or manual mode  ,
            
            show_window();//show data //easy ssd1306
            
            if(should_wake_up(motor->type) && !error_found() && !target_out_of_range(motor->type)) //checking if current position +- wakeup in range and no errors found
                tracker.State = T_ENABLE; //if above or below enable driver
        break;

    }      
}

void manual_tracker(both_motor_t *motor){
    switch(tracker.State){
        case T_ENABLE:
            motor->callbacks.enable(); //if already enabled it will be skiped
            tracker.State = T_DIR_PREP;
        break;
        case T_DIR_PREP:
            if (below_wakeup_threshold(motor->type))
                motor->callbacks.dir_forward(); //same. skip if not changed
            else if (above_wakeup_threshold(motor->type))
                motor->callbacks.dir_backward();
            tracker.State = T_SPIN;
        break;
        case T_SPIN:
            motor->callbacks.run(); //spin little
            motor->callbacks.read_UI();//meanwhile read voltage and current and send last known value before stop
            tracker.State = T_STOP;
        break;
        case T_STOP: //add dead time in actual spinning. Delay time depends if data from top controller received fast, how fast processed an so on
            motor->callbacks.stop(); //stop after spin                
            UART_Receive(&top_controller); // Read current position from top controller          
            if(error_found()) //if error occurs
               tracker.State = T_DISABLE; 
            if (within_tolerance(motor->type)){ //if target is reached +- tolerance
                tracker.State = T_DISABLE;
            }
            else
                tracker.State = T_DIR_PREP; //if not change direction accordingly
        break;
        case T_DISABLE:
            motor->callbacks.disable(); //disable driver
            SendAnswerToWeatherStation(); //send answer to weather station
            tracker.State = T_SLEEP; //go back to checking target and current positions
        break;        
        case T_SLEEP: //in sleep checking 
            
            UART_Receive(&weather_station);// Read target position from weather station
            UART_Receive(&top_controller);// Read current position from top controller

            ADC_read_joystick_XY(); //Reading Joystick
            LatchSwitcher(); //Reading Joystick button if selected auto or manual mode  ,
            
            show_window();//show data //easy ssd1306
            
            if(should_wake_up(motor->type) && !error_found() && !target_out_of_range(motor->type)) //checking if current position +- wakeup in range and no errors found
                tracker.State = T_ENABLE; //if above or below enable driver
        break;

    }      
}
