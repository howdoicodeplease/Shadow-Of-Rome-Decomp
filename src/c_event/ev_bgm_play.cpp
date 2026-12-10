#ifndef RECOVERED_C_EVENT_EV_BGM_PLAY_CPP
#define RECOVERED_C_EVENT_EV_BGM_PLAY_CPP

#include "include/recovered_types.h"

// Recovered from c_event.cpp: ev_bgm_play at 0x2aa040, 20 bytes, linkage ev_bgm_play__10classEVENTFv, return int.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 688) ending in jr ra.
// Member names come from the DWARF record for classEVENT,
// resolved through its base-class chain.

int classEVENT::ev_bgm_play()
{
    mpProc = (unsigned char*)(*(unsigned int*)&mpProc + 1);
    return 1;
}

#endif
