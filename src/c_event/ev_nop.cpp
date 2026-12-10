#ifndef RECOVERED_C_EVENT_EV_NOP_CPP
#define RECOVERED_C_EVENT_EV_NOP_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_nop at 0x2aaba0, 20 bytes, linkage ev_nop__10classEVENTFv, return int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 688) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_nop()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    return 1;
}

#endif
