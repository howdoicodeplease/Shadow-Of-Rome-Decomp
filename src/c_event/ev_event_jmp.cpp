#ifndef RECOVERED_C_EVENT_EV_EVENT_JMP_CPP
#define RECOVERED_C_EVENT_EV_EVENT_JMP_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: classEVENT::ev_event_jmp at 0x2a8740,
// 108 bytes.

int classEVENT::ev_event_jmp()
{
    mpProc++;
    *(unsigned short*)0x4be2ec = mpProc[0] | (mpProc[1] << 8);
    mpProc += 2;
    *(unsigned char*)0x4be2f6 = *mpProc++;
    *(unsigned short*)0x4be2e6 = *mpProc++;
    return 1;
}

#endif
