// Recovered from em22.cpp: em22_attack_stomp at 0x358e40, 720 bytes.

#ifndef RECOVERED_EM22_ATTACK_STOMP_CPP
#define RECOVERED_EM22_ATTACK_STOMP_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition1;      // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                    // +0x0c
    short mDir;                     // +0x10
    unsigned char _pad_12[7];
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[9];
    unsigned char m23;              // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char m2c;              // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;              // +0x35
    unsigned char _pad_36;
    unsigned char m37;              // +0x37
    unsigned char m38;              // +0x38
    unsigned char m39;              // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition1;      // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x4c9 - 0x272];
    signed char mGuard_flag;        // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classCHARACTER *mpTarget;       // +0x514
    unsigned char _pad_518[0x71d - 0x518];
    unsigned char m71d;             // +0x71d
    unsigned char _pad_71e[0x739 - 0x71e];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_FREE mFree;                // +0x9a0
};

extern "C" int Dir_ck(short, short, short);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classCHARACTER *, int);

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

unsigned char em22_attack_stomp(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree = &pEm->mFree;
    bool end = false;

    switch (pEm->mRno3) {
    case 0:
        pFree->m19 = 1;
        pFree->m23 = 0;
        pFree->m37 = 0;
        pEm->mpMotion->set(2562, 64);
        pEm->mMuteki_flag = 15;
        pEm->mRno3++;
        pEm->m71d = 0;
        pEm->mTimer0 = 180;
    case 1:
        if (pEm->mTimer0) {
            pEm->mTimer0--;
        } else {
            end = true;
        }
        if (pEm->mpTarget && !(pEm->mpTarget->mCondition2 & 8)) end = true;
        if (end) return 1;
        if (pFree->mDist < 95.0f && Dir_ck(pEm->mDir_y, pFree->mDir, 0x300) == 0) {
            pFree->m19 = 0;
            pFree->m23 = 0;
            pEm->mCondition1 |= 0x80000000UL;
            com_wep_ex_motion_set(pEm, 0, 0);
            com_attack_param_init(pEm, 0, 1);
            pEm->mpMotion->set(2654, 64);
            se_call(0x3222090b, pEm, pEm->mPos, 0, 0, 0);
            pEm->m71d = 0;
            pEm->mRno3++;
        }
        break;
    case 2:
        if (pEm->m71d & 0x10) pEm->mRno3++;
        if (pEm->mpTarget && !(pEm->mpTarget->mCondition2 & 8) && frame_no_get(pEm->mpMotion, 0) > 40) {
            em22_battle_mode_set(pEm, 10);
            return 0;
        }
    case 3:
        if (pEm->mpMotion->end_check(0)) return 1;
        com_attack_param_set(pEm);
        break;
    }
    em_com_attack_horming(pEm, pEm->mpTarget, 96);
    pEm->mCondition1 |= 0x40000000;
    return 0;
}

#endif
