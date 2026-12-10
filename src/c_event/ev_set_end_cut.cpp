#ifndef RECOVERED_C_EVENT_EV_SET_END_CUT_CPP
#define RECOVERED_C_EVENT_EV_SET_END_CUT_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_set_end_cut at 0x2a8ef0, 40 bytes, linkage ev_set_end_cut__10classEVENTFv, return int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 688; sb 659) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_set_end_cut()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mEnd_cut_no = *mpProc++;
    return 1;
}

#endif
