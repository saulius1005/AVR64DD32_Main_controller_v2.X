/* 
 * File:   timerVar.h
 * Author: Saulius
 *
 * Created on Ketvirtadienis, 2026, lapkritis 19, 20.54
 */

#ifndef TIMERVAR_H
#define	TIMERVAR_H

#include "timers.h"


#ifdef	__cplusplus
extern "C" {
#endif
   
dummy_timer_t TCB2_ms = {
    .set_value = 0,
    .mili_seconds_ticks = 0
};    
    
#ifdef	__cplusplus
}
#endif

#endif	/* TIMERVAR_H */

