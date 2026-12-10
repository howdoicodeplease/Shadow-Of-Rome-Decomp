#ifndef RECOVERED_C_AVOID_OBJ_INIT_CPP
#define RECOVERED_C_AVOID_OBJ_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_avoid_obj.cpp: init at 0x328bf0, 24 bytes, linkage init__14classAVOID_OBJFP14classOBJ_MODEL, return void.
//
// Retail code: 5 store(s) through the object or
// a derived base (sw 0; sb 4; sb 5; sw 96; sh 100) ending in jr ra.
// Member names come from the DWARF record for classAVOID_OBJ,
// resolved through its base-class chain.

void classAVOID_OBJ::init(classOBJ_MODEL* p0)
{
    mpParent = p0;
    mEnable_flag = 0;
    mForm_type = 0;
    mAvoid_propose = 0;
    mPropose_time = 0;
}

#endif
