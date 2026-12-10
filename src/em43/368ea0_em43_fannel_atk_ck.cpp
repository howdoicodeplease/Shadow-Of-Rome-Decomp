// Recovered from em43.cpp: em43_fannel_atk_ck at 0x368ea0, 256 bytes.
// em43_fannel_atk_ck matched (group2)

#ifndef RECOVERED_EM43_FANNEL_ATK_CK_CPP
#define RECOVERED_EM43_FANNEL_ATK_CK_CPP

// em43_fannel_atk_ck at 0x368ea0 (em43.cpp).

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x19];
    unsigned char m19;              // +0x19
    unsigned char m1a;              // +0x1a
};

struct EM43_FREE {
    unsigned char _pad_0[0x10];
    classEMNPC_CORE * pParent;      // +0x10
    unsigned char _pad_14[0x3e - 0x14];
    signed char m3e;                // +0x3e
    unsigned char _pad_3f[0x45 - 0x3f];
    unsigned char m45;              // +0x45
    unsigned char m46;              // +0x46
    unsigned char m47;              // +0x47
    unsigned char _pad_48[0x50 - 0x48];
    unsigned char m50;              // +0x50
    unsigned char _pad_51[0x60 - 0x51];
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x738 - 0x17];
    unsigned char mEmnpc_rno[4];    // +0x738
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EM43_FREE mFree;                // +0x9a0
};

static inline signed char bit_check(classEMNPC_CORE * pParent, signed char bit)
{
    if (pParent && bit > -1 && ((unsigned char)(pParent->m19 >> bit) & 1)) {
        return 1;
    }
    return 0;
}

static inline bool parent_bit_check(classEMNPC_EX * pEm)
{
    return bit_check(pEm->mFree.pParent, pEm->mFree.m3e);
}

static inline void fannel_atk_set(classEMNPC_EX * pEm)
{
    EM43_FREE * pF = &pEm->mFree;

    if (pF->m46 != 1) {
        pF->m47 = 6;
    } else {
        pF->m47 = pEm->mRno2;
    }
    pF->m46 = 1;
    pF->m45 = 0;
}

unsigned char em43_fannel_atk_ck(classEMNPC_EX * pEm)
{
    classEMNPC_CORE * pParent;
    EM43_FREE * pFree;

    pFree = &pEm->mFree;
    if (pFree->m46 != 1) {
        return 0;
    }
    if (!(pFree->m50 & 1)) {
        return 0;
    }
    pParent = pFree->pParent;
    if (pParent && parent_bit_check(pEm) != 0 && (pParent->m1a & 1)) {
        fannel_atk_set(pEm);
        pEm->mEmnpc_rno[0] = 6;
        pEm->mEmnpc_rno[1] = 0;
        pEm->mEmnpc_rno[2] = 0;
        pEm->mEmnpc_rno[3] = 0;
        return 1;
    }
    return 0;
}

#endif
