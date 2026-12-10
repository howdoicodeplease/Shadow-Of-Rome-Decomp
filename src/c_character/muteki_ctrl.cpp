#ifndef RECOVERED_C_CHARACTER_MUTEKI_CTRL_CPP
#define RECOVERED_C_CHARACTER_MUTEKI_CTRL_CPP

#include "include/recovered_types.h"

// Recovered from c_character.cpp: muteki_ctrl at 0x1bb6b0, 32 bytes, linkage muteki_ctrl__14classCHARACTERFv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1229) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classCHARACTER,
// resolved through its base-class chain.

void classCHARACTER::muteki_ctrl()
{
    if ((mMuteki_flag > 0)) {
        mMuteki_flag = (mMuteki_flag + -1);
    }
}

#endif
