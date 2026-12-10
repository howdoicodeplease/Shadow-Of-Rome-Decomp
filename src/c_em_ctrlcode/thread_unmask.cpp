#ifndef RECOVERED_C_EM_CTRLCODE_THREAD_UNMASK_CPP
#define RECOVERED_C_EM_CTRLCODE_THREAD_UNMASK_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode.cpp: thread_unmask at 0x22da60, 32 bytes, linkage thread_unmask__16classEM_CTRLCODEFi, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sb 38) ending in jr ra.
// Member names come from the DWARF record for classEM_CTRLCODE,
// resolved through its base-class chain.

void classEM_CTRLCODE::thread_unmask(int p0)
{
    EMC_THREAD_WORK* pEmc_thread_work = &mEmc_thread_work[p0];
    pEmc_thread_work->mask_flag = 0;
}

#endif
