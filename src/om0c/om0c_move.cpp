#ifndef RECOVERED_OM0C_OM0C_MOVE_CPP
#define RECOVERED_OM0C_OM0C_MOVE_CPP

#include "include/recovered_types.h"

// Recovered from om0c.cpp: om0c_move at 0x400540, 16 bytes, linkage om0c_move__FP7classOM, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sh 624) ending in jr ra.
// Member names come from the DWARF record for classOM,
// resolved through its base-class chain.

void om0c_move(classOM* p0)
{
    p0->mTimer0 = (p0->mTimer0 + 1);
}

#endif
