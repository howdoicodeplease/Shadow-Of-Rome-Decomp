#ifndef RECOVERED_C_EFC08_EFC08_CPP
#define RECOVERED_C_EFC08_EFC08_CPP

#include "include/recovered_types.h"

// Recovered from c_efc08.cpp: Efc08 at 0x1a74f0, 48 bytes, linkage Efc08__FP11classEFFECT, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 35) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classEFFECT,
// resolved through its base-class chain.

void Efc08(classEFFECT* p0)
{
switch (p0->mProg_type) { case 0: p0->mA = *(unsigned char*)((char *)0x4E6991 + 0); break; }
}


#endif
