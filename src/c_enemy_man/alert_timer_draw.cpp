#ifndef RECOVERED_ALERT_TIMER_DRAW_CPP
#define RECOVERED_ALERT_TIMER_DRAW_CPP

#include "include/recovered_types.h"

// Recovered from c_enemy_man.cpp: classENEMY_MAN::alert_timer_draw at
// 0x1d3760, 44 bytes. Draws the suspicion gauge when the timer is active.

void Suspicion_Gauge_On(unsigned int timer);

void classENEMY_MAN::alert_timer_draw()
{
    if (*(signed char*)((char*)this + 0x20) != 0) {
        Suspicion_Gauge_On(*(signed short*)((char*)this + 0x1c));
    }
}

#endif
