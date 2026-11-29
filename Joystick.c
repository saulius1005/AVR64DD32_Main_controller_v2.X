#include "settings.h"
#include "JoystickVar.h"

bool ReadButton(){
	return !(PORTA.IN & PIN1_bm);
}

void LatchSwitcher(){
    if(ReadButton() && !Joystick.LastState){
        Joystick.LatchSwitch ^= 1;
        Joystick.LastState = true;
    }
    else if(!ReadButton() && Joystick.LastState)
        Joystick.LastState = false;
}

