#ifndef RECOVERED_C_CONTROL_CTRL_DUMMY_QUIT_CPP
#define RECOVERED_C_CONTROL_CTRL_DUMMY_QUIT_CPP

#include "include/recovered_types.h"

// Recovered from c_control.cpp: ctrl_dummy_quit at 0x2991a0, 8 bytes, linkage ctrl_dummy_quit__FP9classCTRL, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 944) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void ctrl_dummy_quit(classCTRL* p0)
{
    p0->mFree[0] = 0;
}

#endif
