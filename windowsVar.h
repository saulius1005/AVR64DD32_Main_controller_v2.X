/* 
 * File:   windowsVar.h
 * Author: Saulius
 *
 * Created on Sekmadienis, 2026, lapkritis 22, 19.38
 */

#ifndef WINDOWSVAR_H
#define	WINDOWSVAR_H

#ifdef	__cplusplus
extern "C" {
#endif

sleep_t screen_timer = {
    .seconds = SLEEP_AFTER, //83min or 4?3?2min when working?
    .sleep = false
};


#ifdef	__cplusplus
}
#endif

#endif	/* WINDOWSVAR_H */

