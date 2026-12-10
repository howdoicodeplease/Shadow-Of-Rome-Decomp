#ifndef RECOVERED_C_SHADOW_MOVE_CPP
#define RECOVERED_C_SHADOW_MOVE_CPP

#include "include/recovered_types.h"

// Recovered from c_shadow.cpp: move at 0x3c1b80, 24 bytes, linkage move__11classSHADOWFv, return void.
//
// Retail code: 5 store(s) through the object or
// a derived base (sw 8192; sb 8204; sb 8205; sb 8206; sb 8207) ending in jr ra.
// Member names come from the DWARF record for classSHADOW,
// resolved through its base-class chain.

void classSHADOW::move()
{
    mModel_num = 0;
    mEntryPanel = 0;
    mEntryPlanner = 0;
    mEntryProjection = 0;
    mEntryReflect = 0;
}

#endif
