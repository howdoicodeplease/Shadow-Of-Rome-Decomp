#ifndef RECOVERED_C_EVENT_EV_WORK_SET_CPP
#define RECOVERED_C_EVENT_EV_WORK_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_work_set at 0x2a9c80, 64 bytes, linkage ev_work_set__10classEVENTFv, return int.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 688; sb 649; sw 696) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_work_set()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mCurrent_id = *(unsigned char*)((char *)*(unsigned int*)&mpProc + 0);
    mpCurrent_work = (classOBJ_MODEL*)mpCtrl_work[*mpProc++];
    return 1;
}

#endif
