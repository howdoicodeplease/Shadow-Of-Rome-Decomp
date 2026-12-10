#ifndef RECOVERED_C_EVENT_EV_CAMERA_SPD_CPP
#define RECOVERED_C_EVENT_EV_CAMERA_SPD_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_camera_spd at 0x2a8310, 56 bytes, linkage ev_camera_spd__10classEVENTFv, return int.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 688; sh 960; sw 688) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_camera_spd()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mCamera_spd = (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 0) | (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 1) << 8));
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 2);
    return 1;
}

#endif
