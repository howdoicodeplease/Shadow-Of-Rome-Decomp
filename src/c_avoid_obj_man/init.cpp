#ifndef RECOVERED_C_AVOID_OBJ_MAN_INIT_CPP
#define RECOVERED_C_AVOID_OBJ_MAN_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_avoid_obj_man.cpp: init at 0x328bc0, 16 bytes, linkage init__18classAVOID_OBJ_MANFv, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sh 6144; sh 6146; sb 6148) ending in jr ra.
// Member names come from the DWARF record for classAVOID_OBJ_MAN,
// resolved through its base-class chain.

void classAVOID_OBJ_MAN::init()
{
    mQue_entry_num[0] = 0;
    mQue_entry_num[1] = 0;
    mQue_index = 0;
}

#endif
