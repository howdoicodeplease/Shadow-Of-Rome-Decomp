#ifndef RECOVERED_C_EVENT_EV_FRAME_BASE_SET_CPP
#define RECOVERED_C_EVENT_EV_FRAME_BASE_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_frame_base_set at 0x2a9180, 56 bytes, linkage ev_frame_base_set__10classEVENTFv, return int.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 688; sh 964; sw 688) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_frame_base_set()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mMessage_frame = (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 0) | (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 1) << 8));
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 2);
    return 1;
}

#endif
