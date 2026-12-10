#ifndef RECOVERED_C_EM_SHARING_INIT_CPP
#define RECOVERED_C_EM_SHARING_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_em_sharing.cpp: init at 0x32f330, 36 bytes, linkage init__15classEM_SHARINGFP14classOBJ_MODEL, return void.
//
// Retail code: 8 store(s) through the object or
// a derived base (sw 156; sw 152; sb 0; sb 4; sb 112; sb 113; sb 114; sw 116) ending in jr ra.
// Member names come from the DWARF record for classEM_SHARING,
// resolved through its base-class chain.

void classEM_SHARING::init(classOBJ_MODEL* p0)
{
    mpParent = p0;
    mpList_adr = 0;
    mRoute_task_flag = 0;
    mRoute_task_turn_flag = 0;
    mSight_search_task_flag = 0;
    mSight_search_parts_id = 0;
    mSight_search_check_bit = 0;
    mpSight_search_target = 0;
}

#endif
