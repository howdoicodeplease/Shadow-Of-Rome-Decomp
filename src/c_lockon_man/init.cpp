#ifndef RECOVERED_C_LOCKON_MAN_INIT_CPP
#define RECOVERED_C_LOCKON_MAN_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_lockon_man.cpp: init at 0x176b30, 24 bytes, linkage init__15classLOCKON_MANFv, return void.
//
// Retail code: 5 store(s) through the object or
// a derived base (sb 0; sb 1; sb 2; sb 3; sb 4) ending in jr ra.
// Member names come from the DWARF record for classLOCKON_MAN,
// resolved through its base-class chain.

void classLOCKON_MAN::init()
{
    mQue_entry_num[0] = 0;
    mQue_entry_num[1] = 0;
    mRead_que_no = 0;
    mSystem_cnt = 0;
    mSearch_parts_no = 0;
}

#endif
