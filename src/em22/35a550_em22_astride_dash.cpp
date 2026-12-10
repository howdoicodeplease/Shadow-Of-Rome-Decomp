// Recovered from em22.cpp: em22_astride_dash at 0x35a550, 392 bytes.
// nested target/rno0 check, em22_battle_mode_set inline

// em22_astride_dash at 0x35a550, 392 bytes.

#ifndef RECOVERED_EM22_ASTRIDE_DASH_CPP
#define RECOVERED_EM22_ASTRIDE_DASH_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x382 - 0xa0];
    short mLife;                    // +0x382
};

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

struct EM22_FREE {
    unsigned char _pad_0[8];
    classOBJ_MODEL *mpTgt;          // +0x8
    float mDist;                    // +0xc
    unsigned char _pad_10[2];
    short mDir_diff;                // +0x12
    unsigned char _pad_14[5];
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char m23;              // +0x23
    unsigned short m24;             // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char m2c;              // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;              // +0x35
    unsigned char _pad_36;
    unsigned char m37;              // +0x37
    unsigned char m38;              // +0x38
    unsigned char m39;              // +0x39
    unsigned char _pad_3a;
    unsigned char m3b;              // +0x3b
};

class classEMNPC_EX {
public:
    unsigned char _pad_0;
    unsigned char mRno0;            // +0x1
    unsigned char _pad_2[0x14];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    unsigned char *mpJnt;           // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x248 - 0x220];
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[0x270 - 0x24c];
    int mTimer0;                    // +0x270
    unsigned char _pad_274[0x4c9 - 0x274];
    signed char mGuard_flag;        // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    signed char mCom_attack_tame_flag; // +0x651
    unsigned char _pad_652[0x71d - 0x652];
    unsigned char mAttack_hit_flag; // +0x71d
    unsigned char _pad_71e[0x739 - 0x71e];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char mEmnpc_rno2;      // +0x73a
    unsigned char _pad_73b[0x9a0 - 0x73b];
    EM22_FREE mFree;                // +0x9a0
};

extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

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

static inline int abs_s(int a) { return a < 0 ? -a : a; }

unsigned char em22_astride_dash(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;

    pFree = &pEm->mFree;
    if (pEm->mpTarget) {
        if (pEm->mRno0 != 0 && pEm->mRno0 != 2)
            return 1;
    } else {
        return 1;
    }
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m19 = 0;
        pFree->m23 = 1;
        pEm->mpMotion->set(0xa02, 0x40);
        pEm->mTimer0 = 120;
        pEm->mRno3++;
        break;
    case 1:
        if (pEm->mTimer0)
            pEm->mTimer0--;
        else
            return 1;
        if (pFree->mDist < 200.0f && abs_s(pFree->mDir_diff) < 200) {
            em22_battle_mode_set(pEm, 27);
            return 0;
        }
        break;
    }
    em_com_attack_horming(pEm, pEm->mpTarget, 32);
    return 0;
}

#endif
