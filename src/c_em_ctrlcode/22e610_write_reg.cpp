#ifndef RECOVERED_C_EM_CTRLCODE_WRITE_REG_CPP
#define RECOVERED_C_EM_CTRLCODE_WRITE_REG_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::write_reg at
// 0x22e610, 244 bytes.  A 42-entry jump table (pinned at 0x49f500 with
// --rodata): ids 0..15 store ival into the integer free registers
// (+0x5e4), 16..31 store fval into the overlapping float free registers,
// 32 the result register (+0x5d4), 35..38 the timer/timer-add shorts
// (+0x624..+0x62a), 39 the watch/function result short depending on the
// current thread id, 40 the message-disable byte (+0x637) and 41 clears
// the resume flags of thread 0 and mEmc_run_thread.  33/34 are no-ops and
// any other id calls mpReg_write_prog_adr (+0xc).
//
// The float store needs a raw byte address:
// `int n = id - 16; *(float *)((char *)mFree_reg.f + n * 4) = fval;`.
// Array indexing (`mFree_reg.f[id - 16]`) lets MWCC fold the offset into
// the dispatch's scaled id, and `id & 0x0f` emits andi; the byte add keeps
// the addiu/sll pair.  Case 41 needs a `&mEmc_thread_work[mEmc_run_thread]`
// pointer local so the final address is `addu a0,v1`.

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
    void *mpReg_read_prog_adr;
    void (*mpReg_write_prog_adr)();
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

    void write_reg(int ival, float fval, int id);
};

void classEM_CTRLCODE::write_reg(int ival, float fval, int id)
{
    switch (id) {
    case 0: case 1: case 2: case 3:
    case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11:
    case 12: case 13: case 14: case 15:
        mFree_reg.i[id] = ival;
        break;
    case 16: case 17: case 18: case 19:
    case 20: case 21: case 22: case 23:
    case 24: case 25: case 26: case 27:
    case 28: case 29: case 30: case 31: {
        int n = id - 16;
        *(float *)((char *)mFree_reg.f + n * 4) = fval;
        break;
    }
    case 32:
        mEmc_result_reg = ival;
        break;
    case 33:
    case 34:
        break;
    case 35:
        mTimer[0] = (short)ival;
        break;
    case 36:
        mTimer[1] = (short)ival;
        break;
    case 37:
        mTimer_add[0] = (short)ival;
        break;
    case 38:
        mTimer_add[1] = (short)ival;
        break;
    case 39:
        if (mpCurrent_thread->id == 0)
            mWatch_func_result_reg = (short)ival;
        else
            mFunc_result_reg = (short)ival;
        break;
    case 40:
        mEmc_message_disable_flag = (signed char)ival;
        break;
    case 41: {
        mEmc_thread_work[0].resume_flag = 0;
        EMC_THREAD_WORK *pTh = &mEmc_thread_work[mEmc_run_thread];
        pTh->resume_flag = 0;
        break;
    }
    default:
        if (mpReg_write_prog_adr != 0)
            mpReg_write_prog_adr();
        break;
    }
}

#endif
