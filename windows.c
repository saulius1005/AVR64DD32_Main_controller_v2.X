#include "settings.h"
#include "windowsVar.h"

bool screen_sleep_timer_Checker(){ //sleep time depends from timeout or success of the ws and ts + other calculations. when timeout both it took "1 second" took ~0.8s, when module works normal "1 second" took.... need test 
    if(screen_timer.seconds > 0)
            screen_timer.seconds--;   
    return (screen_timer.seconds == 0);
}

void screen_saver(){
    static bool last_latch = false;
    static int8_t last_X = 0;
    static int8_t last_Y = 0;
    
    if((Joystick.LatchSwitch != last_latch) || (Joystick.X_Axis != last_X) || (Joystick.Y_Axis != last_Y)){
        screen_timer.seconds = SLEEP_AFTER; //resseting sleep timer every time when use button, or xy analog
        if(screen_timer.sleep){ //if sleeping wake up
            screen_sleep(false);
        }
        screen_timer.sleep = false;
    }  
    if(screen_sleep_timer_Checker() && !screen_timer.sleep){
        screen_sleep(true);
        screen_timer.sleep = true;
    }
    
    last_latch = Joystick.LatchSwitch;
    last_X = Joystick.X_Axis;
    last_Y = Joystick.Y_Axis;
}

void show_window(){
    
    //need to add screen sleep
    
    screen_saver();
    
    if(screen_timer.sleep)//ignore if screen sleeping
        return;
    
    screen_write_formatted_text("%d", 0, ALIGN_LEFT, screen_timer.seconds);
    
    //screen_write_formatted_text("%2d %2d ", 0, ALIGN_LEFT, Joystick.X_Axis, Joystick.Y_Axis); //Joystick steps debug. With current settings from 2 to -2 (-2, -1, 0, 1, 2)
    
    screen_write_formatted_text("%s  T%s", 0, ALIGN_RIGHT, Joystick.LatchSwitch ? "Manual mode": " Auto mode ", ws_data.Device_ID);
    
    screen_write_formatted_text("---------------------", 1, ALIGN_CENTER);

    screen_write_formatted_text("W.S: %s ", 2, ALIGN_LEFT, weather_station.status == CRC_ERROR ? "crc" : weather_station.status == TIMEOUT_ERROR ? "tmo" : "   ");

    screen_write_formatted_text(" T.C: %s", 2, ALIGN_RIGHT, top_controller.status == CRC_ERROR ? "crc" : top_controller.status == TIMEOUT_ERROR ? "tmo" : "   ");

    screen_write_formatted_text("---------------------", 3, ALIGN_CENTER);

    screen_write_formatted_text("Am %2dV %dA ", 4, ALIGN_LEFT, SU.out / 10, SI.out / 100);
    screen_write_formatted_text(" Em %2dV %dA", 4, ALIGN_RIGHT, LU.out / 10, LI.out / 100);

    screen_write_formatted_text("---------------------", 5, ALIGN_CENTER);
    
    screen_write_formatted_text("Target:", 6, ALIGN_LEFT);
    screen_write_formatted_text("a.%3d° e.%2d°", 6, ALIGN_RIGHT, ws_data.AZ / 100, ws_data.EL / 100 );

    screen_write_formatted_text("Current:", 7, ALIGN_LEFT);
    screen_write_formatted_text("a.%3d° e.%2d°", 7, ALIGN_RIGHT, sensor_data.AZ, sensor_data.EL);  
}
