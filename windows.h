/* 
 * File:   windows.h
 * Author: Saulius
 *
 * Created on Sekmadienis, 2026, lapkritis 22, 19.37
 */

#ifndef WINDOWS_H
#define	WINDOWS_H

#ifdef	__cplusplus
extern "C" {
#endif

#define SLEEP_AFTER 300 //sleep after 300 something Not seconds! more like timeout or normal work checks in sleep state (tracker)
    
typedef struct {
    uint32_t seconds;
    bool sleep;
}sleep_t;

extern sleep_t screen_timer;    
    
void show_window();


#ifdef	__cplusplus
}
#endif

#endif	/* WINDOWS_H */

