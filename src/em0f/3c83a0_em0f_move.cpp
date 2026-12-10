#ifndef RECOVERED_EM0F_MOVE_CPP
#define RECOVERED_EM0F_MOVE_CPP

// Recovered from em0f.cpp: em0f_move at 0x3c83a0, 136 bytes.
// If mCtrl_type is set, tests bit (mSub_type + 0x58) of the global bit table
// at 0x552230.  When set, clears mMuteki_flag from -1 to 0 and sets bit 0 of
// the 64-bit mCondition; otherwise mMuteki_flag becomes -1 and mCondition
// gets 0x20000000.  The separate `word` and `mask` locals are what keep the
// table load and the mask in retail's v1/a1 order with 32-bit sllv/lw; a
// combined expression either reorders them or, with 1UL, emits dsllv/lwu.

extern unsigned int DAT_00552230[];

class classEMNPC_CORE {
public:
    unsigned char pad0[0x10];
    unsigned char mCtrl_type;
    unsigned char mSub_type;
    unsigned char pad1[0x20 - 0x12];
    unsigned long mCondition;
    unsigned char pad2[0x4cd - 0x28];
    signed char mMuteki_flag;
};

void em0f_move(classEMNPC_CORE *pEm)
{
    if (pEm->mCtrl_type == 0)
        return;
    unsigned int idx = pEm->mSub_type + 0x58;
    unsigned int word = DAT_00552230[idx >> 5];
    unsigned int mask = 1 << (idx & 31);
    if (word & mask) {
        if (pEm->mMuteki_flag == -1)
            pEm->mMuteki_flag = 0;
        pEm->mCondition |= 1;
    } else {
        pEm->mMuteki_flag = -1;
        pEm->mCondition |= 0x20000000UL;
    }
}

#endif
