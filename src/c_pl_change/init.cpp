#ifndef RECOVERED_C_PL_CHANGE_INIT_CPP
#define RECOVERED_C_PL_CHANGE_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_pl_change.cpp: init at 0x310440, 32 bytes, linkage init__14classPL_CHANGEFv, return void.
//
// Retail code: 5 store(s) through the object or
// a derived base (sb 0; sb 0; sb 1; sb 2; sb 3) ending in jr ra.
// Member names come from the DWARF record for classPL_CHANGE,
// resolved through its base-class chain.

void classPL_CHANGE::init()
{
    *(unsigned char*)((char *)0x4EA14B) = 1;
    mSub_rno0 = 0;
    mSub_rno1 = 0;
    mSub_rno2 = 0;
    mSub_rno3 = 0;
}

#endif
