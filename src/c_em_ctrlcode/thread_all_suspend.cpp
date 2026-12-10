#ifndef RECOVERED_C_EM_CTRLCODE_THREAD_ALL_SUSPEND_CPP
#define RECOVERED_C_EM_CTRLCODE_THREAD_ALL_SUSPEND_CPP

#include "include/recovered_types.h"

// Recovered from c_em_ctrlcode.cpp: thread_all_suspend at 0x22dba0, 72 bytes, linkage thread_all_suspend__16classEM_CTRLCODEFv, return void.
//
// Retail code: 16 store(s) through the object or
// a derived base (sb 40; sb 37; sb 220; sb 217; sb 400; sb 397; sb 580; sb 577; sb 760; sb 757; sb 940; sb 937; sb 1120; sb 1117; sb 1300; sb 1297) ending in jr ra.
// Member names come from the DWARF record for classEM_CTRLCODE,
// resolved through its base-class chain.

void classEM_CTRLCODE::thread_all_suspend()
{
    mEmc_thread_work[0].status = 2;
    mEmc_thread_work[0].resume_flag = 0;
    mEmc_thread_work[1].status = 2;
    mEmc_thread_work[1].resume_flag = 0;
    mEmc_thread_work[2].status = 2;
    mEmc_thread_work[2].resume_flag = 0;
    mEmc_thread_work[3].status = 2;
    mEmc_thread_work[3].resume_flag = 0;
    mEmc_thread_work[4].status = 2;
    mEmc_thread_work[4].resume_flag = 0;
    mEmc_thread_work[5].status = 2;
    mEmc_thread_work[5].resume_flag = 0;
    mEmc_thread_work[6].status = 2;
    mEmc_thread_work[6].resume_flag = 0;
    mEmc_thread_work[7].status = 2;
    mEmc_thread_work[7].resume_flag = 0;
}

#endif
