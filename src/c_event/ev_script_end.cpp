#ifndef RECOVERED_C_EVENT_EV_SCRIPT_END_CPP
#define RECOVERED_C_EVENT_EV_SCRIPT_END_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_script_end at 0x2aab20, 16 bytes, linkage ev_script_end__10classEVENTFv, return int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 688) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_script_end()
{
    mpProc = mpRetProc;
    return 1;
}

#endif
