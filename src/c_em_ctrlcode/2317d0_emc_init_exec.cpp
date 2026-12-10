#ifndef RECOVERED_C_EM_CTRLCODE_EMC_INIT_EXEC_CPP
#define RECOVERED_C_EM_CTRLCODE_EMC_INIT_EXEC_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::emc_init_exec at
// 0x2317d0, 200 bytes.  Returns -1 when mpEmc_code_adr[0] (+0x14) is null.
// Otherwise it points mpCurrent_thread (+0x5c4) at the inline
// mEmc_thread_work (+0x24), clears status/read_depth/sleep_timer, chains
// pCode_top_adr and pRead_adr[0] from mpEmc_code_adr[0], zeroes the
// thread_id union (+0x70) and sets read_program_id (+0x50) = -1, then runs
// the same status switch as emc_read: status 0 decrements a positive
// read_depth (status 4, return 3) or clears status (return 0); status 1 and
// all others return unchanged.
//
// Do not keep a `pTh` local: `mpCurrent_thread = &mEmc_thread_work;` plus
// direct mEmc_thread_work member accesses is what puts `move s0,a0` in the
// bnez delay and the addiu after the branch.  A pTh local keeps the block
// address in a1 and shifts the whole prologue.  The code pointer is stored
// through the chained assignment so the load is shared by pCode_top_adr and
// pRead_adr[0].  The depth test uses the same int+signed-char cast pair as
// emc_read.

struct EMC_THREAD_WORK {
    signed char id;
    signed char resume_flag;
    signed char mask_flag;
    char reserved[1];
    signed char status;
    signed char read_depth;
    short sleep_timer;
    unsigned char *pCode_top_adr;
    char pad1[0x28 - 0xc];
    unsigned char *pRead_adr[8];
    unsigned char *pSleep_adr;
    unsigned char *pResume_adr;
    int read_program_id;
    char pad2[0x70 - 0x54];
    int thread_id;
};

class classEM_CTRLCODE {
public:
    char pad0[0x14];
    unsigned char *mpEmc_code_adr[4];
    EMC_THREAD_WORK mEmc_thread_work;
    char pad1[0x5c4 - (0x24 + sizeof(EMC_THREAD_WORK))];
    EMC_THREAD_WORK *mpCurrent_thread;

    int emc_init_exec();
};

extern "C" int ext_0022e890(classEM_CTRLCODE *);

int classEM_CTRLCODE::emc_init_exec()
{
    if (mpEmc_code_adr[0] == 0)
        return -1;
    mpCurrent_thread = &mEmc_thread_work;
    mEmc_thread_work.status = 0;
    mEmc_thread_work.read_depth = 0;
    mEmc_thread_work.pCode_top_adr =
        mEmc_thread_work.pRead_adr[0] = mpEmc_code_adr[0];
    mEmc_thread_work.thread_id = 0;
    mEmc_thread_work.read_program_id = -1;
    mEmc_thread_work.sleep_timer = 0;
    int end_status = ext_0022e890(this);
    switch (end_status) {
    case 0: {
        int depth = mpCurrent_thread->read_depth;
        if (depth != 0) {
            if ((signed char)depth > 0)
                mpCurrent_thread->read_depth = depth - 1;
            mpCurrent_thread->status = 4;
            end_status = 3;
        } else {
            mpCurrent_thread->status = 0;
        }
        break;
    }
    case 1:
        break;
    }
    return end_status;
}

#endif
