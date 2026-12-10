// Recovered from c_em_ctrlcode.cpp: reserved_thread_chg at 0x22d8d0, 304 bytes.
// big10 clean C

// classEM_CTRLCODE::reserved_thread_chg at 0x22d8d0, 304 bytes.

#ifndef RECOVERED_RESERVED_THREAD_CHG_CPP
#define RECOVERED_RESERVED_THREAD_CHG_CPP

// Carries out a thread change reserved by thread_chg_reserve: suspends the
// running thread (saving its resume address), signals the new one, resets it
// to the reserved flow and breaks any task wait.

class classWORK_CORE;

class EMC_THREAD_WORK {
public:
    signed char id;
    signed char resume_flag;
    signed char mask_flag;
    signed char reserved[1];
    signed char status;
    signed char read_depth;
    short sleep_timer;
    unsigned char *(pCode_top_adr[8]);
    unsigned char *(pRead_adr[8]);
    unsigned char *pSleep_adr;
    unsigned char *pResume_adr;
    unsigned int read_program_id[8];
    unsigned int thread_id[8];
    unsigned int data_no[8];
    unsigned char flow_no;
    unsigned char flow_step_rno0;
    unsigned char flow_step_rno1;
    unsigned char flow_step_rno2;
};

class classEM_CTRLCODE {
public:
    void *mpReleation_adr;
    void *mpCmd_prog_adr;
    void *mpReg_read_prog_adr;
    void *mpReg_write_prog_adr;
    void *mpPreset_func_prog_adr;
    unsigned char *(mpEmc_code_adr[4]);
    EMC_THREAD_WORK mEmc_thread_work[8];
    EMC_THREAD_WORK *mpCurrent_thread;
    short mEmc_run_thread;
    unsigned char mEmc_test_flag;
    signed char mEmc_thread_chg_flag;
    unsigned char *mpEmc_suspend_delay_adr;
    int mEmc_suspend_delay_depth;
    int mEmc_result_reg;
    short mWatch_func_result_reg;
    short mFunc_result_reg;
    int mEmc_manage_work_num;
    classWORK_CORE *mpEmc_manage_work;
    int mFree_reg_i[16];
    short mTimer[2];
    short mTimer_add[2];
    int mTask_id;
    unsigned char mTask_rno0;
    unsigned char mTask_rno1;
    unsigned char mTask_rno2;
    unsigned char mTask_rno3;
    signed char mEmc_task_wait_flag;
    signed char mEmc_task_resume_break_flag;
    signed char mEmc_prog_break_flag;
    signed char mEmc_message_disable_flag;
    signed char mEmc_thread_chg_rsv_flag;
    signed char mEmc_rsv_thread;
    signed char mEmc_rsv_flow;
    signed char mEmc_rsv_set_flag;

    void run_thread_signal()
    {
        EMC_THREAD_WORK *pTh = &mEmc_thread_work[mEmc_run_thread];
        if (pTh->status == 2) {
            pTh->status = 3;
            pTh->resume_flag = 1;
            pTh->mask_flag = 0;
        }
    }
    void thread_reset(int no)
    {
        EMC_THREAD_WORK *pEmc_thread_work = &mEmc_thread_work[no];
        pEmc_thread_work->status = 0;
        pEmc_thread_work->pSleep_adr = 0;
        mEmc_thread_work[0].mask_flag = 0;
    }
    void thread_flow_reset(int no)
    {
        EMC_THREAD_WORK *pEmc_thread_work = &mEmc_thread_work[no];
        *(unsigned int *)&pEmc_thread_work->flow_no = 0;
    }
    void task_wait_break(EMC_THREAD_WORK *p0)
    {
        if (p0 != 0) {
            p0->status = 0;
            p0->pSleep_adr = 0;
        }
        mpEmc_suspend_delay_adr = 0;
        mEmc_task_wait_flag = 0;
        mEmc_thread_work[0].mask_flag = 0;
        *(unsigned int *)&mTask_rno0 = 0;
    }
    void reserved_thread_chg();
};

void classEM_CTRLCODE::reserved_thread_chg()
{
    int d0;
    EMC_THREAD_WORK *pTh;

    if (mEmc_thread_chg_rsv_flag) {
        d0 = mEmc_rsv_thread;
        if (d0 == -1) {
            d0 = mEmc_run_thread;
        }
        pTh = &mEmc_thread_work[mEmc_run_thread];
        if (mEmc_run_thread != d0) {
            pTh->status = 2;
            mEmc_run_thread = d0;
            if (mpCurrent_thread->id && !mEmc_task_wait_flag) {
                pTh->pResume_adr = mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth];
            }
            run_thread_signal();
        }
        mEmc_thread_chg_flag = 1;
        pTh = &mEmc_thread_work[d0];
        thread_reset(d0);
        thread_flow_reset(d0);
        mEmc_thread_chg_flag = 2;
        *(unsigned int *)&mEmc_thread_work[d0].flow_no = mEmc_rsv_flow;
        task_wait_break(pTh);
        mEmc_rsv_set_flag = 1;
    }
    mEmc_thread_chg_rsv_flag = 0;
}

#endif
