#ifndef RECOVERED_C_EVENT_EV_CPSAVE_JMP_CPP
#define RECOVERED_C_EVENT_EV_CPSAVE_JMP_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: classEVENT::ev_cpsave_jmp at 0x2a8810,
// 120 bytes.

int classEVENT::ev_cpsave_jmp()
{
    mpProc++;
    *(unsigned char*)0x4be2ff = *mpProc++;
    *(unsigned short*)0x4be2ea = mpProc[0] | (mpProc[1] << 8);
    mpProc += 2;
    *(unsigned char*)0x4be2f5 = *mpProc++;
    mStatus |= 0x100;
    return 2;
}

#endif
