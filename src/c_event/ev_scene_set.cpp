#ifndef RECOVERED_C_EVENT_EV_SCENE_SET_CPP
#define RECOVERED_C_EVENT_EV_SCENE_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_scene_set at 0x2a8710, 44 bytes, linkage ev_scene_set__10classEVENTFv, return int.
//
// Retail code: 2 store(s) through the object or
// a derived base (sw 688; sh 0) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_scene_set()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    *(unsigned short*)((char *)0x4BE2E0) = *mpProc++;
    return 1;
}

#endif
