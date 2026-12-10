#ifndef RECOVERED_C_EVENT_EV_SET_BEGIN_CUT_CPP
#define RECOVERED_C_EVENT_EV_SET_BEGIN_CUT_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_set_begin_cut at 0x2a8f20, 40 bytes, linkage ev_set_begin_cut__10classEVENTFv, return int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 688; sb 658) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_set_begin_cut()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mBegin_cut_no = *mpProc++;
    return 1;
}

#endif
