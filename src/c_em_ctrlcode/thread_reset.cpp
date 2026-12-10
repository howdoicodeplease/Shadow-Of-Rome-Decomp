#ifndef RECOVERED_C_EM_CTRLCODE_THREAD_RESET_CPP
#define RECOVERED_C_EM_CTRLCODE_THREAD_RESET_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode.cpp: thread_reset at 0x22dbf0, 40 bytes, linkage thread_reset__16classEM_CTRLCODEFi, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sb 40; sw 108; sb 38) ending in jr ra.
// Member names come from the DWARF record for classEM_CTRLCODE,
// resolved through its base-class chain.

void classEM_CTRLCODE::thread_reset(int p0)
{
    EMC_THREAD_WORK* pEmc_thread_work = &mEmc_thread_work[p0];
    pEmc_thread_work->status = 0;
    pEmc_thread_work->pSleep_adr = 0;
    mEmc_thread_work[0].mask_flag = 0;
}

#endif
