#ifndef RECOVERED_C_EVENT_EV_AREA_RETURN_CPP
#define RECOVERED_C_EVENT_EV_AREA_RETURN_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_area_return at 0x2a8890, 44 bytes, linkage ev_area_return__10classEVENTFv, return int.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 688; sw 688; sw 644) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_area_return()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mStatus = (mStatus | 1024);
    return 2;
}

#endif
