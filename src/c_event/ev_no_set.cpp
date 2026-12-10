#ifndef RECOVERED_C_EVENT_EV_NO_SET_CPP
#define RECOVERED_C_EVENT_EV_NO_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_no_set at 0x2a92a0, 60 bytes, linkage ev_no_set__10classEVENTFv, return int.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 688; sh 650; sh 652) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_no_set()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mEvent_no = *mpProc++;
    mEvent_type = *mpProc++;
    return 1;
}

#endif
