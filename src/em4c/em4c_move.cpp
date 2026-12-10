#ifndef RECOVERED_EM4C_EM4C_MOVE_CPP
#define RECOVERED_EM4C_EM4C_MOVE_CPP

#include "include/recovered_types.h"

// Recovered from em4c.cpp: em4c_move at 0x3c99e0, 40 bytes, linkage em4c_move__FP13classEMNPC_EX, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 1909; sh 0) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEMNPC_EX,
// resolved through its base-class chain.

void em4c_move(classEMNPC_EX* p0)
{
    p0->mHead_move_mask_flag = 1;
    short* pEmnpc_free = (short*)(p0->mEmnpc_free);
    if ((*(short*)&p0->mEmnpc_free[0] > 0)) {
        *(short*)&pEmnpc_free[0] = (*(short*)&p0->mEmnpc_free[0] + -1);
    }
}

#endif
