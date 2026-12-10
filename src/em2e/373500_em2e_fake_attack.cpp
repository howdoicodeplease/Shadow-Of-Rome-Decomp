// Recovered from em2e.cpp: em2e_fake_attack at 0x373500, 620 bytes.
// big10 clean C

#ifndef RECOVERED_EM2E_FAKE_ATTACK_CPP
#define RECOVERED_EM2E_FAKE_ATTACK_CPP

// Recovered from em2e.cpp: em2e_fake_attack at 0x373500.
#ifndef RECOVERED_em2e_fake_attack_CPP
#define RECOVERED_em2e_fake_attack_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

struct EM2E_FREE {
    float m0;                       // +0x00
    unsigned char _pad_4[0x2d];
    unsigned char m31;              // +0x31
    unsigned char _pad_32[8];
    unsigned char m3a;              // +0x3a
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[23];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x17c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x514 - 0x220];
    classEMNPC_EX *mpTarget;        // +0x514
    unsigned char _pad_518[0x665 - 0x518];
    signed char mCom_damage_type;   // +0x665
    unsigned char _pad_666[0x739 - 0x666];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x266];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, int);
extern "C" int seq_get(classMOTION_SPLINE *, int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classEMNPC_EX *, int);
extern "C" void em2e_set_action(classEMNPC_EX *, unsigned char);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);

void em2e_fake_attack(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree;

    pEm->mCondition |= 0x40000000;
    pFree = &pEm->mFree;

    switch (pEm->mRno3) {
    case 0:
        pFree->m3a = 1;
        pFree->m31 = 0;
        pEm->mpMotion->set((pEm->mCom_damage_type ? 123 : 120) | 0xa00, 64);
        pEm->mRno3++;
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 54) {
            if (pFree->m0 < 160.0f) {
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->set(2632, 64);
                pEm->mCondition |= 0x80000000;
                com_attack_param_init(pEm, 0, 7);
                pEm->mRno3 = 10;
            } else {
                if (RAND() % 3 == 0) {
                    se_call(0x302e090c, pEm, pEm->mPos, 0, 0, 0);
                }
                pFree->m31 = 3;
                pFree->m3a = 1;
                pEm->mRno3 = 20;
            }
        }
        break;
    case 10:
        seq_get(pEm->mpMotion, 0);
        if (frame_no_get(pEm->mpMotion, 0) > 60) {
            pFree->m31 = 3;
            pFree->m3a = 0;
            pEm->mRno3 = 20;
        }
        com_attack_param_set(pEm);
        break;
    case 20:
        if (pEm->mpMotion->end_check(0)) {
            if (pFree->m0 < 300.0f) {
                em2e_set_action(pEm, 56);
            } else {
                pEm->mEmnpc_rno1 = 1;
            }
        }
        break;
    }
    if (pEm->mpTarget) {
        em_com_attack_horming(pEm, pEm->mpTarget, 69);
    }
}

#endif

#endif
