#ifndef RECOVERED_C_EM_CTRLCODE_EMC_MAIN_EXEC_CORE_CPP
#define RECOVERED_C_EM_CTRLCODE_EMC_MAIN_EXEC_CORE_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::emc_main_exec_core at
// 0x231510, 496 bytes.  Returns -1 when mpEmc_code_adr[1] (+0x18) is null
// or thread_id >= 8, and 2 when the thread's mask_flag (+2) is set.
// Otherwise it makes the thread current and runs its status machine:
//   0: clear read_depth, chain pCode_top_adr = pRead_adr[0] =
//      mpEmc_code_adr[1], set thread_id, read_program_id = -1,
//      sleep_timer = 0
//   1: if sleep_timer > 0, decrement it and return 1 while non-zero;
//      then status = 0 and pRead_adr[read_depth] = pSleep_adr
//   2: return 1
//   3: status = 0 and pRead_adr[read_depth] = pResume_adr
//   4: status = 0
// Then clears mEmc_prog_break_flag (+0x636), runs the emc_read status
// switch on 0x22e890(this) and, when that returns 0, sets pResume_adr from
// mpEmc_code_adr[1]; finally clears resume_flag and returns the status.
//
// Case 1 must use a 32-bit temp: `int sleep = pTh->sleep_timer;` then
// `sleep--; pTh->sleep_timer = sleep; if ((short)sleep != 0) return 1;`.
// Decrementing the short member directly reloads it with `lh` instead of
// reusing the value with retail's dsll32/dsra32 short re-extension.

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
    char pad3[0xb0 - 0x74];
    int flow_status;
};

class classEM_CTRLCODE {
public:
    char pad0[0x14];
    unsigned char *mpEmc_code_adr[4];
    EMC_THREAD_WORK mEmc_thread_work[8];
    EMC_THREAD_WORK *mpCurrent_thread;
    char pad1[0x636 - 0x5c8];
    signed char mEmc_prog_break_flag;
    char pad2[0x640 - 0x637];

    int emc_main_exec_core(int thread_id);
};

extern "C" int ext_0022e890(classEM_CTRLCODE *);

int classEM_CTRLCODE::emc_main_exec_core(int thread_id)
{
    EMC_THREAD_WORK *pTh;

    if (mpEmc_code_adr[1] == 0)
        return -1;
    if (thread_id >= 8)
        return -1;
    pTh = &mEmc_thread_work[thread_id];
    if (pTh->mask_flag != 0)
        return 2;
    mpCurrent_thread = pTh;
    switch (pTh->status) {
    case 0:
        pTh->read_depth = 0;
        pTh->pCode_top_adr = pTh->pRead_adr[0] = mpEmc_code_adr[1];
        pTh->thread_id = thread_id;
        pTh->read_program_id = -1;
        pTh->sleep_timer = 0;
        break;
    case 1: {
        int sleep = pTh->sleep_timer;
        if (sleep > 0) {
            sleep--;
            pTh->sleep_timer = sleep;
            if ((short)sleep != 0)
                return 1;
        }
        pTh->status = 0;
        pTh->pRead_adr[pTh->read_depth] = pTh->pSleep_adr;
        break;
    }
    case 2:
        return 1;
    case 3:
        pTh->status = 0;
        pTh->pRead_adr[pTh->read_depth] = pTh->pResume_adr;
        break;
    case 4:
        pTh->status = 0;
        break;
    }
    mEmc_prog_break_flag = 0;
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
    if (end_status == 0)
        mpCurrent_thread->pResume_adr = mpEmc_code_adr[1];
    mpCurrent_thread->resume_flag = 0;
    return end_status;
}

#endif
