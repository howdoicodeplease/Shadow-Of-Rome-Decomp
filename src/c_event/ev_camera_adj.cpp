#ifndef RECOVERED_C_EVENT_EV_CAMERA_ADJ_CPP
#define RECOVERED_C_EVENT_EV_CAMERA_ADJ_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_camera_adj at 0x2a88c0, 128 bytes, linkage ev_camera_adj__10classEVENTFv, return int.
//
// Retail code: 7 store(s) through the object or
// a derived base (sw 688; sh 944; sw 688; sh 946; sw 688; sh 948; sw 688) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_camera_adj()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    mCamera_adj[0] = (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 0) | (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 1) << 8));
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 2);
    mCamera_adj[1] = (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 0) | (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 1) << 8));
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 2);
    mCamera_adj[2] = (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 0) | (*(unsigned char*)((char *)*(unsigned int*)&mpProc + 1) << 8));
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 2);
    return 1;
}

#endif
