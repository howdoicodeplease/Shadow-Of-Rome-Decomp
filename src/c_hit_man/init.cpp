#ifndef RECOVERED_C_HIT_MAN_INIT_CPP
#define RECOVERED_C_HIT_MAN_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_hit_man.cpp: init at 0x172fa0, 12 bytes, linkage init__12classHIT_MANFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 0; sb 1) ending in jr ra.
// Member names come from the DWARF record for classHIT_MAN,
// resolved through its base-class chain.

void classHIT_MAN::init()
{
    mQue_entry_num = 0;
    mRelation_weapon_type = 0;
}

#endif
