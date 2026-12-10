#ifndef RECOVERED_C_CONTROL_CTRL_QUIT_CPP
#define RECOVERED_C_CONTROL_CTRL_QUIT_CPP

#include "include/recovered_types.h"

// Recovered from c_control.cpp: ctrl_quit at 0x298ed0, 12 bytes, linkage ctrl_quit__9classCTRLFv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 20) ending in jr ra.
// Member names come from the DWARF record for classCTRL,
// resolved through its base-class chain.

void classCTRL::ctrl_quit()
{
    *(unsigned int*)&mRno0 = 2;
}

#endif
