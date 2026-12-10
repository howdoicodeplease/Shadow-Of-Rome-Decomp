#ifndef RECOVERED_C_FADE_TASK_FADE_OFF_CPP
#define RECOVERED_C_FADE_TASK_FADE_OFF_CPP

#include "include/recovered_types.h"

// Recovered from c_fade_task.cpp: fade_off at 0x21e650, 36 bytes, linkage fade_off__14classFADE_TASKFv, return void.
//
// Retail code: 5 store(s) through the object or
// a derived base (sb 0; sb 1; sb 2; sb 3; sw 8) ending in jr ra.
// Member names come from the DWARF record for classFADE_TASK,
// resolved through its base-class chain.

void classFADE_TASK::fade_off()
{
    mRno0 = 2;
    mRno1 = 0;
    mRno2 = 0;
    mRno3 = 0;
    mFade_attr = (mFade_attr | 2);
}

#endif
