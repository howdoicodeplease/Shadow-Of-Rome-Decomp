#ifndef RECOVERED_C_EVENT_EV_PLAYER_CHANGE_CPP
#define RECOVERED_C_EVENT_EV_PLAYER_CHANGE_CPP

#include "include/recovered_types.h"

class classSAVEDATA {
public:
    void pl_change(unsigned char id, unsigned char kind);
};

extern classSAVEDATA g_savedata;

// Recovered from c_event.cpp: classEVENT::ev_player_change at 0x2a87b0,
// 84 bytes.

int classEVENT::ev_player_change()
{
    mpProc++;
    g_savedata.pl_change(mpProc[0], mpProc[1]);
    mpProc += 2;
    return 1;
}

#endif
