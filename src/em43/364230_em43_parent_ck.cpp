#ifndef RECOVERED_EM43_PARENT_CK_CPP
#define RECOVERED_EM43_PARENT_CK_CPP

// Recovered from em43.cpp: em43_parent_ck at 0x364230, 192 bytes.
// Returns the first position in a bit range whose bit is *clear* in
// pParent->mFree1 (+0x19), or -1.  The range depends on mSub_type (+0x11):
// 0..2, 3..3 or 4..4.  pParent is EM43_FREE::pParent from mEmnpc_free
// (+0x9a0 + 0x10), loaded before the switch so MWCC fills the first branch
// delay.  All three failures (null parent, empty range, exhausted loop)
// share one `ret: return -1;` block; separate returns duplicate the `li -1`.
// The bit test keeps the `(unsigned char)` cast so MWCC emits the redundant
// `andi 0xff` before `& 1`, as in em2e_bird_num_ck.  The loop continues while
// the bit is set, so the source returns on `bit == 0`.

class classEMNPC_CORE {
public:
    unsigned char pad0[0x19];
    unsigned char mFree1;
};

struct EM43_FREE {
    unsigned char pad0[0x10];
    classEMNPC_CORE *pParent;
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x11];
    unsigned char mSub_type;
    unsigned char pad1[0x9a0 - 0x12];
    signed char mEmnpc_free[96];
};

signed char em43_parent_ck(classEMNPC_EX *pEm)
{
    unsigned char i, i_st, i_end;
    classEMNPC_CORE *pParent = ((EM43_FREE *)pEm->mEmnpc_free)->pParent;
    switch (pEm->mSub_type) {
    case 0: i_st = 0; i_end = 3; break;
    case 1: i_st = 3; i_end = 4; break;
    case 2: i_st = 4; i_end = 5; break;
    }
    if (pParent == 0)
        goto ret;
    for (i = i_st; i < i_end; i++) {
        if ((((unsigned char)(pParent->mFree1 >> i)) & 1) == 0)
            return (signed char)i;
    }
ret:
    return -1;
}

#endif
