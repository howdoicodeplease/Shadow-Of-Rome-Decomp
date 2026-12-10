// Recovered from em43.cpp: em43_battle_offensive at 0x3692d0, 344 bytes.
// em43_battle_offensive

#ifndef RECOVERED_EM43_BATTLE_OFFENSIVE_CPP
#define RECOVERED_EM43_BATTLE_OFFENSIVE_CPP

// em43_battle_offensive at 0x3692d0 (344 bytes, em43.cpp).

class classEMNPC_CORE;

class classPLAYER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2; // +0x30
};

struct EM43_FREE {
    unsigned char _pad_0[0x10];
    classEMNPC_CORE * pParent; // +0x10
    unsigned char _pad_14[0x36 - 0x14];
    short m36;                 // +0x36
    short m38;                 // +0x38
    unsigned char _pad_3a[0x45 - 0x3a];
    unsigned char m45;         // +0x45
    unsigned char m46;         // +0x46
    unsigned char m47;         // +0x47
    unsigned char m48;         // +0x48
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;       // +0x16
    unsigned char _pad_17[0x28 - 0x17];
    unsigned long mCondition;  // +0x28
    unsigned char _pad_30[0x514 - 0x30];
    classPLAYER * mpTarget;    // +0x514
    unsigned char _pad_518[4];
    void * mpWeapon;           // +0x51c
    unsigned char _pad_520[0x738 - 0x520];
    unsigned char mEmnpc_rno0; // +0x738
    unsigned char mEmnpc_rno1; // +0x739
    unsigned char mEmnpc_rno2; // +0x73a
    unsigned char mEmnpc_rno3; // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EM43_FREE mFree;           // +0x9a0
};

extern classPLAYER * DAT_004e6e60;
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

static inline void em43_rno_set(classEMNPC_EX * pEm, unsigned char rno)
{
    EM43_FREE * pFree = &pEm->mFree;

    if (pFree->m46 != 1)
        pFree->m47 = rno;
    else
        pFree->m47 = pEm->mRno2;
    pFree->m46 = 1;
    pFree->m45 = 0;
    pEm->mEmnpc_rno0 = rno;
    pEm->mEmnpc_rno1 = 0;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

void em43_battle_offensive(classEMNPC_EX * pEm)
{
    EM43_FREE * pFree;
    classEMNPC_CORE * pParent;
    classPLAYER * pPl;

    pFree = &pEm->mFree;
    pParent = pFree->pParent;
    pPl = DAT_004e6e60;
    if (pPl->mCondition2 & 0x42) {
        if (pFree->m38 < 300)
            pFree->m38 = 300;
    }
    if (pFree->m38)
        pFree->m38--;
    if (pFree->m45) {
        pEm->mpTarget = pPl;
        if (pEm->mpWeapon) {
            em43_rno_set(pEm, 7);
        } else if (pParent) {
            em43_rno_set(pEm, 2);
        } else {
            pEm->mFree.m48 = 1;
            em43_rno_set(pEm, 1);
        }
    }
}

#endif
