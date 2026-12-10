#ifndef RECOVERED_C_CHARACTER_APPEAL_CTRL_CPP
#define RECOVERED_C_CHARACTER_APPEAL_CTRL_CPP

#include "include/recovered_types.h"

// Recovered from c_character.cpp: appeal_ctrl at 0x1bb5d0, 32 bytes, linkage appeal_ctrl__14classCHARACTERFv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1232) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classCHARACTER,
// resolved through its base-class chain.

void classCHARACTER::appeal_ctrl()
{
    if ((mAppeal_flag > 0)) {
        mAppeal_flag = (mAppeal_flag + -1);
    }
}

#endif
