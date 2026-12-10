#ifndef RECOVERED_C_EM_CTRLCODE_THREAD_CHG_RESERVE_CANCEL_CPP
#define RECOVERED_C_EM_CTRLCODE_THREAD_CHG_RESERVE_CANCEL_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode.cpp: thread_chg_reserve_cancel at 0x22da00, 8 bytes, linkage thread_chg_reserve_cancel__16classEM_CTRLCODEFv, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 1592) ending in jr ra.
// Member names come from the DWARF record for classEM_CTRLCODE,
// resolved through its base-class chain.

void classEM_CTRLCODE::thread_chg_reserve_cancel()
{
    mEmc_thread_chg_rsv_flag = 0;
}

#endif
