#ifndef RECOVERED_C_EM_CTRLCODE_THREAD_CHG_RESERVE_CPP
#define RECOVERED_C_EM_CTRLCODE_THREAD_CHG_RESERVE_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode.cpp: thread_chg_reserve at 0x22da10, 20 bytes, linkage thread_chg_reserve__16classEM_CTRLCODEFii, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sb 1592; sb 1593; sb 1594) ending in jr ra.
// Member names come from the DWARF record for classEM_CTRLCODE,
// resolved through its base-class chain.

void classEM_CTRLCODE::thread_chg_reserve(int p0, int p1)
{
    mEmc_thread_chg_rsv_flag = 1;
    mEmc_rsv_thread = p0;
    mEmc_rsv_flow = p1;
}

#endif
