#ifndef RECOVERED_C_EM_CTRLCODE_READ_REG_CPP
#define RECOVERED_C_EM_CTRLCODE_READ_REG_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::read_reg at
// 0x22e710, 372 bytes.  A 41-entry jump table (pinned at 0x49f5b0 with
// --rodata) reads the 16 integer and 16 float free registers at +0x5e4,
// the result register (+0x5d4), a 32-bit pseudo-random value at
// DAT_004ec270, the timer/timer-add shorts (+0x624..+0x62a), the
// watch/function result shorts (+0x5d8/+0x5da) and the message-disable
// byte (+0x637); the type (1 int, 2 float) is returned.  Unhandled ids
// call mpReg_read_prog_adr (+0x8) and return its value.
//
// The float index needs an explicit int n = id - 16; local: using
// mFree_reg.f[id - 16] lets MWCC fold the offset into the dispatch's
// scaled id (id*4 - 64) and lose the addiu/sll pair, while
// id & 0x0f emits andi.  The named temp blocks the fold and reproduces
// retail's ddiu v0,a3,-16; sll v1,v0,2.  The random case must be a
// chained assignment so the stored value is reused instead of reloading
// the global.

struct EMC_THREAD_WORK {
    signed char id;
    signed char resume_flag;
    char pad[178];
};

union EMC_FREE_REG {
    int i[16];
    float f[16];
};

class classEM_CTRLCODE {
public:
    void *mpReleation_adr;
    void *mpCmd_prog_adr;
    int (*mpReg_read_prog_adr)();
    void *mpReg_write_prog_adr;
    void *mpPreset_func_prog_adr;
    unsigned char *mpEmc_code_adr[4];
    EMC_THREAD_WORK mEmc_thread_work[8];
    EMC_THREAD_WORK *mpCurrent_thread;
    short mEmc_run_thread;
    char pad2[0x5d4 - 0x5ca];
    int mEmc_result_reg;
    short mWatch_func_result_reg;
    short mFunc_result_reg;
    char pad3[0x5e4 - 0x5dc];
    EMC_FREE_REG mFree_reg;
    short mTimer[2];
    short mTimer_add[2];
    char pad4[0x637 - 0x62c];
    signed char mEmc_message_disable_flag;

    int read_reg(long *pIbuff, float *pFbuff, int id);
};

extern unsigned int DAT_004ec270;

int classEM_CTRLCODE::read_reg(long *pIbuff, float *pFbuff, int id)
{
    switch (id) {
    case 0: case 1: case 2: case 3:
    case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11:
    case 12: case 13: case 14: case 15:
        *pIbuff = mFree_reg.i[id];
        return 1;
    case 16: case 17: case 18: case 19:
    case 20: case 21: case 22: case 23:
    case 24: case 25: case 26: case 27:
    case 28: case 29: case 30: case 31:
        int n = id - 16;
        *pFbuff = mFree_reg.f[n];
        return 2;
    case 32:
        *pIbuff = mEmc_result_reg;
        return 1;
    case 33:
        *pIbuff = DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1)
                                 ^ 0x873ca9e5;
        return 1;
    case 34:
        *pIbuff = 0;
        return 1;
    case 35:
        *pIbuff = mTimer[0];
        return 1;
    case 36:
        *pIbuff = mTimer[1];
        return 1;
    case 37:
        *pIbuff = mTimer_add[0];
        return 1;
    case 38:
        *pIbuff = mTimer_add[1];
        return 1;
    case 39:
        if (mpCurrent_thread->id == 0)
            *pIbuff = mWatch_func_result_reg;
        else
            *pIbuff = mFunc_result_reg;
        return 1;
    case 40:
        *pIbuff = mEmc_message_disable_flag;
        return 1;
    default:
        if (mpReg_read_prog_adr != 0)
            return mpReg_read_prog_adr();
        return 0;
    }
}

#endif
