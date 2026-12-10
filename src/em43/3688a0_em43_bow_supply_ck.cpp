#ifndef RECOVERED_EM43_BOW_SUPPLY_CK_CPP
#define RECOVERED_EM43_BOW_SUPPLY_CK_CPP

// Recovered from em43.cpp: em43_bow_supply_ck at 0x3688a0, 160 bytes.
// classEMNPC_EX::mEmnpc_free (+0x9a0) is an EM43_FREE.  The checks are:
// atk_ban_timer (+0x38) decrements when set; reaction_allow_flag (+0x50)
// must have bit 2; pParent (+0x10) must have bit 1 of its mFree2 (+0x1a);
// and mpWeapon[0] (+0x51c) must be non-zero.  All three failures share one
// ret0 block (goto, not separate returns).  The old_rno1 (+0x46) load is
// addressed off pEm directly, while the old_rno2 (+0x47) stores use a
// second pointer local, pFree2, materialised after the checks - that is what
// puts retail's `addiu a1,a0,2464` in the beq delay slot.  The success path
// stores old_rno1=1, action_flag(+0x45)=0, and rno0/rno1/rno2/rno3
// (+0x738..+0x73b) = 9/0/0/0, returning 1.

class classWEAPON;

class classEMNPC_CORE {
public:
    unsigned char pad0[0x1a];
    unsigned char mFree2;
};

struct EM43_FREE {
    unsigned char pad0[0x10];
    classEMNPC_CORE *pParent;
    unsigned char pad1[0x38 - 0x14];
    short atk_ban_timer;
    unsigned char pad2[0x45 - 0x3a];
    unsigned char action_flag;
    unsigned char old_rno1;
    unsigned char old_rno2;
    unsigned char pad3[0x50 - 0x48];
    unsigned char reaction_allow_flag;
    unsigned char pad4[0x60 - 0x51];
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x16];
    unsigned char mRno2;
    unsigned char pad1[0x51c - 0x17];
    classWEAPON *mpWeapon[13];
    unsigned char pad2[0x738 - 0x550];
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    unsigned char pad3[0x9a0 - 0x73c];
    signed char mEmnpc_free[96];
};

int em43_bow_supply_ck(classEMNPC_EX *pEm)
{
    EM43_FREE *pFree = (EM43_FREE *)pEm->mEmnpc_free;
    classEMNPC_CORE *pParent = pFree->pParent;
    if (pFree->atk_ban_timer != 0)
        pFree->atk_ban_timer--;
    if ((pFree->reaction_allow_flag & 4) == 0)
        goto ret0;
    if ((pParent->mFree2 & 2) == 0)
        goto ret0;
    if (pEm->mpWeapon[0] == 0)
        goto ret0;
    EM43_FREE *pFree2 = (EM43_FREE *)pEm->mEmnpc_free;
    if (((EM43_FREE *)pEm->mEmnpc_free)->old_rno1 != 1)
        pFree2->old_rno2 = 9;
    else
        pFree2->old_rno2 = pEm->mRno2;
    pFree2->old_rno1 = 1;
    pFree2->action_flag = 0;
    pEm->mEmnpc_rno0 = 9;
    pEm->mEmnpc_rno1 = 0;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
    return 1;
ret0:
    return 0;
}

#endif
