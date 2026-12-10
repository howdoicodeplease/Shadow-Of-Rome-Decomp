#ifndef RECOVERED_C_EVENT_EV_LIGHT_SET_CPP
#define RECOVERED_C_EVENT_EV_LIGHT_SET_CPP

#include "include/recovered_types.h"

class classLIGHT {
public:
    void set_active(unsigned int no, bool f);
};

extern classLIGHT g_light;

// Recovered from c_event.cpp: classEVENT::ev_light_set at 0x2a8350,
// 104 bytes.

int classEVENT::ev_light_set()
{
    unsigned char idx;
    unsigned int flag;

    mpProc++;
    idx = *mpProc++;
    flag = *mpProc++;
    if ((mStatus & 0x802) == 0) {
        g_light.set_active(idx, flag != 0);
    }
    return 1;
}

#endif
