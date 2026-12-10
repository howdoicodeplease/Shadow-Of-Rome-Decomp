#ifndef RECOVERED_C_AVOID_OBJ_FORM_SET_CPP
#define RECOVERED_C_AVOID_OBJ_FORM_SET_CPP

#include "include/recovered_types.h"

// Recovered from c_avoid_obj.cpp: form_set at 0x328bd0, 28 bytes, linkage form_set__14classAVOID_OBJFifff, return void.
//
// Retail code: 5 store(s) through the object or
// a derived base (sb 5; sw 80; sw 84; sw 88; sb 4) ending in jr ra.
// Member names come from the DWARF record for classAVOID_OBJ,
// resolved through its base-class chain.

void classAVOID_OBJ::form_set(int p0, float p1, float p2, float p3)
{
    mForm_type = p0;
    mSize[0] = p1;
    mSize[1] = p2;
    mSize[2] = p3;
    mEnable_flag = 1;
}

#endif
