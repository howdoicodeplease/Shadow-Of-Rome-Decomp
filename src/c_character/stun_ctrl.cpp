#ifndef RECOVERED_C_CHARACTER_STUN_CTRL_CPP
#define RECOVERED_C_CHARACTER_STUN_CTRL_CPP

#include "include/recovered_types.h"

// Recovered from c_character.cpp: classCHARACTER::stun_ctrl at
// 0x1bb660, 72 bytes. The current stun point is latched in a local so the
// guard, the add and the clamp all read the same value, as retail does with
// a1 held across the two guards.

void classCHARACTER::stun_ctrl()
{
    short point = mStun_point;
    if ((point < mStun_point_max) && ((mCondition2 & 0x4fe) == 0)) {
        mStun_point = (short)(point + mStun_point_dec);
        if (mStun_point < 0) {
            mStun_point = 0;
        }
    }
}

#endif
