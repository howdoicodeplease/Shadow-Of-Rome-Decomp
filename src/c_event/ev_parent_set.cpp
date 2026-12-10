#ifndef RECOVERED_C_EVENT_EV_PARENT_SET_CPP
#define RECOVERED_C_EVENT_EV_PARENT_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_parent_set at 0x2a83c0, 84 bytes, linkage ev_parent_set__10classEVENTFv, return int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 688; sw 1712) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_parent_set()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    *(unsigned int*)((char *)mpCtrl_work[*mpProc++] + 1712) = (*(unsigned int*)&mpCtrl_work[*mpProc++] + 80);
    return 1;
}

#endif
