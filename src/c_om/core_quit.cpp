#ifndef RECOVERED_C_OM_CORE_QUIT_CPP
#define RECOVERED_C_OM_CORE_QUIT_CPP

#include "include/recovered_types.h"

// Recovered from c_om.cpp: core_quit at 0x1989c0, 12 bytes, linkage core_quit__7classOMFv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 20) ending in jr ra.
// Member names come from the DWARF record for classOM,
// resolved through its base-class chain.

void classOM::core_quit()
{
    *(unsigned int*)&mRno0 = 2;
}

#endif
