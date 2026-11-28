#include "settings.h"
#include "windowsVar.h"

void show_window(){
    
    //need to add screen sleep
    
    screen_write_formatted_text("%s  T%s", 0, ALIGN_RIGHT, Joystick.Button ? "Manual mode": " Auto mode ", ws_data.Device_ID);
    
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
