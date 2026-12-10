#ifndef RECOVERED_C_AVOID_OBJ_MAN_PREPARE_CPP
#define RECOVERED_C_AVOID_OBJ_MAN_PREPARE_CPP

#include "include/recovered_types.h"

// Recovered from c_avoid_obj_man.cpp: prepare at 0x328ba0, 32 bytes, linkage prepare__18classAVOID_OBJ_MANFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 6148; sh 6144) ending in jr ra.
// Member names come from the DWARF record for classAVOID_OBJ_MAN,
// resolved through its base-class chain.

void classAVOID_OBJ_MAN::prepare()
{
    mQue_index = (mQue_index ^ 1);
    mQue_entry_num[mQue_index] = 0;
}

#endif
