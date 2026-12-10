#ifndef RECOVERED_EM_HUMAN_FUNC_HUMAN_MOTION_PLAY_FUNC_ENTRY_CPP
#define RECOVERED_EM_HUMAN_FUNC_HUMAN_MOTION_PLAY_FUNC_ENTRY_CPP

#include "include/recovered_types.h"

// Recovered from em_human_func.cpp: Human_motion_play_func_entry at 0x24fab0, 8 bytes, linkage Human_motion_play_func_entry__FP13classEMNPC_EXPv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 2588) ending in jr ra.
// Member names come from the DWARF record for classEMNPC_EX,
// resolved through its base-class chain.

void Human_motion_play_func_entry(classEMNPC_EX* p0, void* p1)
{
    p0->mpMot_play_func_adr = p1;
}

#endif
