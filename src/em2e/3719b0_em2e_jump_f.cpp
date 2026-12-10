// Recovered from em2e.cpp: em2e_jump_f at 0x3719b0, 352 bytes.
// big10 clean C

#ifndef RECOVERED_EM2E_JUMP_F_CPP
#define RECOVERED_EM2E_JUMP_F_CPP

// Recovered from em2e.cpp: em2e_jump_f at 0x3719b0.
#ifndef RECOVERED_em2e_jump_f_CPP
#define RECOVERED_em2e_jump_f_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

struct EM2E_FREE {
    unsigned char _pad_0[0x31];
    unsigned char mFlag31;          // +0x31
    unsigned char _pad_32[9];
    unsigned char mFlag3b;          // +0x3b
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[23];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x78];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x168];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x380 - 0x220];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x4cd - 0x384];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x739 - 0x4ce];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x266];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);

void em2e_jump_f(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;

    pFree->mFlag31 = 0;
    pFree->mFlag3b = 1;
    switch (pEm->mRno3) {
    case 0:
        com_wep_ex_motion_set(pEm, 4, 111);
        pEm->mpMotion->set(2597, 64);
        if (pEm->mLife < pEm->mLife_max / 2) {
            frame_add_set(pEm->mpMotion, 320, 0);
        }
        pEm->mMuteki_flag = -1;
        if (RAND() & 1) {
            se_call(0x222e090a, pEm, pEm->mPos, 0, 0, 0);
        }
        pEm->mRno3++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mAng_y += 2048;
            pEm->mpMotion->set(14, 64);
            pEm->mMuteki_flag = 1;
            pEm->mEmnpc_rno1 = 1;
            return;
        }
        break;
    }
}

#endif

#endif
