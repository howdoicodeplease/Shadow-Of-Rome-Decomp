#include "include/recovered_types.h"

void classEM_CTRLCODE::prog_break()
{
    EMC_THREAD_WORK* thread = mpCurrent_thread;
    if (thread != 0) {
        thread->status = 0;
        thread->pSleep_adr = 0;
    }
    mpEmc_suspend_delay_adr = 0;
    mEmc_task_wait_flag = 0;
    mEmc_thread_work[0].mask_flag = 0;
    *(unsigned int*)&mTask_rno0 = 0;
    mpCurrent_thread->status = 0;
    mpCurrent_thread->pSleep_adr = 0;
    mEmc_prog_break_flag = 1;
}
