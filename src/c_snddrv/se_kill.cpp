#ifndef RECOVERED_C_SNDDRV_SE_KILL_CPP
#define RECOVERED_C_SNDDRV_SE_KILL_CPP

#include "include/recovered_types.h"

// Recovered from c_snddrv.cpp: se_kill at 0x229210, 56 bytes, linkage se_kill__11classSNDDRVFUiUi, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 8592; sw 8596; sb 12663) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classSNDDRV,
// resolved through its base-class chain.

void classSNDDRV::se_kill(unsigned int p0, unsigned int p1)
{
    if ((mKill_entry_num < 64)) {
        int index = mKill_entry_num; SEKILL_ENTRY* pKill_entry_tbl = &Kill_entry_tbl[index];
        *(unsigned int*)&pKill_entry_tbl->G_I_T_R = p0;
        pKill_entry_tbl->Dis_id = p1;
        mKill_entry_num = ((unsigned int)(mKill_entry_num) + 1);
    }
}

#endif
