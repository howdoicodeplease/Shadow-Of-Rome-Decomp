#ifndef RECOVERED_C_EM_CTRLCODE_MODEL_MANAGE_INIT_CPP
#define RECOVERED_C_EM_CTRLCODE_MODEL_MANAGE_INIT_CPP

// Recovered from c_em_ctrlcode.cpp: classEM_CTRLCODE::model_manage_init at
// 0x22ded0, 120 bytes.  Allocates num unsigned-int slots from the classHEAP
// at 0x4bd6c0 (`malloc(size, 16)`), stores the pointer at +0x5e0 and the
// count at +0x5dc, clears the block through Clear_mem (0x1d72c0) and returns
// the pointer; on allocation failure the count is cleared too.
//
// The malloc size must be `num * sizeof(unsigned int)`, not `num * 4`:
// both fold to the same value, but the unsigned sizeof expression is not
// CSE-able with the `mp + num` pointer scale, so MWCC recomputes the shift
// from num after the call with only s0/s1 saved.  `num * 4` keeps num*4 in
// an extra saved register (132 B, 64-byte frame), and indexing the member
// `mEmc_manage_work_num` reloads it (128 B).

class classHEAP {
public:
    void *malloc(unsigned int size, int align_mask);
};

extern classHEAP DAT_004bd6c0;

class classEM_CTRLCODE {
public:
    char pad0[0x5dc];
    int mEmc_manage_work_num;
    unsigned int *mpEmc_manage_work;

    unsigned int *model_manage_init(int num);
};

extern void Clear_mem(unsigned int *a0, unsigned int *a1);

unsigned int *classEM_CTRLCODE::model_manage_init(int num)
{
    mpEmc_manage_work = (unsigned int *)DAT_004bd6c0.malloc(
        num * sizeof(unsigned int), 16);
    if (mpEmc_manage_work != 0) {
        mEmc_manage_work_num = num;
        Clear_mem(mpEmc_manage_work, mpEmc_manage_work + num);
    } else {
        mEmc_manage_work_num = 0;
    }
    return mpEmc_manage_work;
}

#endif
