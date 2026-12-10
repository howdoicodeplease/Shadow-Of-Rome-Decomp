#ifndef RECOVERED_C_EVENT_EV_WORK_EXCEPT_CPP
#define RECOVERED_C_EVENT_EV_WORK_EXCEPT_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_work_except at 0x2a9b80, 52 bytes, linkage ev_work_except__10classEVENTFv, return int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 688; sw 704) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_work_except()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mpCtrl_work[*mpProc++] = (classOBJ_MODEL*)-1;
    return 1;
}

#endif
