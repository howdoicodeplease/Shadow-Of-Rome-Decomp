#ifndef RECOVERED_C_EVENT_EV_MAPSELECT_JMP_CPP
#define RECOVERED_C_EVENT_EV_MAPSELECT_JMP_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_mapselect_jmp at 0x2a8980, 32 bytes, linkage ev_mapselect_jmp__10classEVENTFv, return int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 688; sw 644) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_mapselect_jmp()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mStatus = (mStatus | 512);
    return 2;
}

#endif
