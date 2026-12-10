#ifndef RECOVERED_C_EVENT_EV_RESULT_JMP_CPP
#define RECOVERED_C_EVENT_EV_RESULT_JMP_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_result_jmp at 0x2a8940, 56 bytes, linkage ev_result_jmp__10classEVENTFv, return int.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 688; sb 0; sw 644) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_result_jmp()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    *(unsigned char*)((char *)0x4BE2FE) = *mpProc++;
    mStatus = (mStatus | 4096);
    return 2;
}

#endif
