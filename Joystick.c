#include "settings.h"
#include "JoystickVar.h"

bool ReadButton(){
	return !(PORTA.IN & PIN1_bm);
}

void LatchSwitcher(){
    
    Joystick.Button = ReadButton();
    
    if(Joystick.Button && !Joystick.LastState){
        Joystick.LatchSwitch ^= 1;
        Joystick.LastState = true;
    }
    else if(!Joystick.Button && Joystick.LastState)
        Joystick.LastState = false;
}

