#ifndef RECOVERED_C_EVENT_EV_TELOP_JMP_CPP
#define RECOVERED_C_EVENT_EV_TELOP_JMP_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: classEVENT::ev_telop_jmp at 0x2a8a20,
// 120 bytes.

int classEVENT::ev_telop_jmp()
{
    mpProc++;
    *(unsigned char*)0x4be2d9 = *mpProc++;
    *(unsigned short*)0x4be2ea = mpProc[0] | (mpProc[1] << 8);
    mpProc += 2;
    *(unsigned char*)0x4be2f5 = *mpProc++;
    mStatus |= 0x2000;
    return 2;
}

#endif
