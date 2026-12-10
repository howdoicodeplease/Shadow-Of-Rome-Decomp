#ifndef RECOVERED_C_EVENT_EV_MOVIE_PLAY_CPP
#define RECOVERED_C_EVENT_EV_MOVIE_PLAY_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: classEVENT::ev_movie_play at 0x2a86a0,
// 100 bytes.

int classEVENT::ev_movie_play()
{
    if ((mStatus & 0x802) == 0) {
        *(unsigned char*)0x4be2da = mpProc[1];
        *(unsigned short*)0x4be2de = mpProc[2] | (mpProc[3] << 8);
        mStatus |= 0x4800;
        mMessage_cnt = 0;
        mMessage_frame = 0;
    }
    mpProc = mpProc + 4;
    return 1;
}

#endif
