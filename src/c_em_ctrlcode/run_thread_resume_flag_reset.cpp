#ifndef RECOVERED_C_EM_CTRLCODE_RUN_THREAD_RESUME_FLAG_RESET_CPP
#define RECOVERED_C_EM_CTRLCODE_RUN_THREAD_RESUME_FLAG_RESET_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode.cpp: run_thread_resume_flag_reset at 0x22da30, 40 bytes, linkage run_thread_resume_flag_reset__16classEM_CTRLCODEFv, return void.
//
// Retail code: 2 store(s) through the object or
// a derived base (sb 37; sb 37) ending in jr ra.
// Member names come from the DWARF record for classEM_CTRLCODE,
// resolved through its base-class chain.

void classEM_CTRLCODE::run_thread_resume_flag_reset()
{
    mEmc_thread_work[0].resume_flag = 0;
    int index = mEmc_run_thread; EMC_THREAD_WORK* pEmc_thread_work = &mEmc_thread_work[index];
    pEmc_thread_work->resume_flag = 0;
}

#endif
