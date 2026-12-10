#ifndef RECOVERED_C_EM_SHARING_MAN_SCENE_INIT_CPP
#define RECOVERED_C_EM_SHARING_MAN_SCENE_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_em_sharing_man.cpp: scene_init at 0x32fdc0, 20 bytes, linkage scene_init__19classEM_SHARING_MANFv, return void.
//
// Retail code: 4 store(s) through the object or
// a derived base (sw 0; sw 4; sw 8; sw 12) ending in jr ra.
// Member names come from the DWARF record for classEM_SHARING_MAN,
// resolved through its base-class chain.

void classEM_SHARING_MAN::scene_init()
{
    mpList_tag = 0;
    mpList_last = 0;
    mList_entry_num = 0;
    mpRoute_search_list = 0;
}

#endif
