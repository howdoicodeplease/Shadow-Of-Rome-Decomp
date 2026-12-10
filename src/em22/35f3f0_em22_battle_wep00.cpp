// Recovered from em22.cpp: em22_battle_wep00 at 0x35f3f0, 736 bytes.
// em22 wep00 think, from wep01

// em22_battle_wep00 at 0x35f3f0, 736 bytes.

#ifndef RECOVERED_EM22_BATTLE_WEP00_CPP
#define RECOVERED_EM22_BATTLE_WEP00_CPP

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                     // +0x02
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;             // +0x30
};

struct EM22_FREE {
    unsigned char _pad_0[0x14];
    unsigned char m14;                     // +0x14
    unsigned char _pad_15[0x1f - 0x15];
    unsigned char m1f;                     // +0x1f
    unsigned char _pad_20[0x26 - 0x20];
    short m26;                             // +0x26
    unsigned char _pad_28[0x2c - 0x28];
    unsigned char m2c;                     // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;                     // +0x35
    unsigned char _pad_36[0x38 - 0x36];
    unsigned char m38;                     // +0x38
    unsigned char m39;                     // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[0x380 - 0x18];
    short mLife_max;                       // +0x380
    short mLife;                           // +0x382
    unsigned char _pad_384[0x4c9 - 0x384];
    signed char mGuard_flag;               // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL * mpTarget;             // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x739 - 0x524];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char mEmnpc_rno2;             // +0x73a
    unsigned char _pad_73b[0x9a0 - 0x73b];
    EM22_FREE mFree;                       // +0x9a0
};

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
extern unsigned char DAT_004b15e0[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b15e8[] __attribute__((section(".sdata")));

// Leaves the battle think for battle state `no`.
static inline void em22_battle_mode_set(classEMNPC_EX * pEm, int no)
{
    EM22_FREE * pFree = &pEm->mFree;

    pEm->mRno2 = no;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->mGuard_flag = 0;
    pFree->m2c = 0;
    pFree->m35 = 0;
    if (pEm->mMuteki_flag < 0) {
        pEm->mMuteki_flag = 1;
    }
    if (pFree->m38) {
        pFree->m38--;
    }
    if (pFree->m39) {
        pFree->m39--;
    }
}

void em22_battle_wep00(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree = &pEm->mFree;

    switch (pFree->m14) {
    case 2:
        em22_battle_mode_set(pEm, DAT_004b15e8[RAND_STEP() & 7]);
        break;
    case 1:
        em22_battle_mode_set(pEm, 1);
        break;
    case 0:
        em22_battle_mode_set(pEm, DAT_004b15e0[RAND_STEP() & 7]);
        break;
    case 3:
        em22_battle_mode_set(pEm, 0);
        break;
    }
    if (pFree->m26) {
        pFree->m26--;
    } else if (pFree->m14) {
        em22_battle_mode_set(pEm, 20);
        pFree->m26 = RAND_STEP() % 3 + 4;
    }
}

#endif
