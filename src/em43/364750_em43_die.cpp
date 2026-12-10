// Recovered from em43.cpp: em43_die at 0x364750, 828 bytes.
// em43_die; group2; parent-bit inline takes pEm (pF/pParent locals)

#ifndef RECOVERED_EM43_DIE_CPP
#define RECOVERED_EM43_DIE_CPP

#include "include/vu0.h"

class classADJ_SCR_LINE;
class classCHARACTER;
class classEMNPC_CORE;
class classENEMY_MAN;
class classOBJ_MODEL;
class classWEAPON;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classEMNPC_PARENT {
public:
    unsigned char _pad_0[0x18];
    unsigned char m18;
    unsigned char m19;
};

struct EM43_FREE {
    unsigned char _pad_0[0x10];
    classEMNPC_PARENT *pParent;     // +0x10
    unsigned char _pad_14[0x1c - 0x14];
    float spd_y;                    // +0x1c
    unsigned char _pad_20[0x3e - 0x20];
    signed char m3e;                // +0x3e
    unsigned char _pad_3f[0x60 - 0x3f];
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2; // +0x16
    unsigned char _pad_17[0x30 - 0x17];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x71e - 0x524];
    unsigned char mDie_flag; // +0x71e
    unsigned char _pad_71f[0x9a0 - 0x71f];
    EM43_FREE mFree;                // +0x9a0
};

extern classADJ_SCR_LINE DAT_004bd8c0;
extern classENEMY_MAN DAT_004e7ce0;

extern "C" unsigned int attr_get(classMOTION_SPLINE *, unsigned int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void kill_set(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" unsigned int Set_SOR_Dead_blood(classCHARACTER *, unsigned char);
extern "C" void dead_start(classEMNPC_CORE *);

static inline void parent_bit_clr(classEMNPC_EX *pEm)
{
    classEMNPC_PARENT *pParent;
    EM43_FREE *pF;

    pF = &pEm->mFree;
    pParent = pF->pParent;

    if (pParent && pF->m3e > -1) {
        pParent->m18 &= ~(1 << pF->m3e);
        pParent->m19 &= ~(1 << pF->m3e);
    }
}

void em43_die(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR pos;
    EM43_FREE * pFree;
    unsigned int attr;
    float height;

    pFree = &pEm->mFree;
    attr = attr_get(pEm->mpMotion, 0);
    pEm->mCondition2 |= 0x400000000UL;
    switch (pEm->mRno2) {
    case 0:
        parent_bit_clr(pEm);
        pEm->mMuteki_flag = -1;
        if (pEm->mpWeapon[1]) {
            throw_param_set(pEm->mpWeapon[1], -1, 0);
        } else if (pEm->mpWeapon[0]) {
            throw_param_set(pEm->mpWeapon[0], -1, 0);
        }
        if (pEm->mDie_flag == 3) {
            pEm->mRno2 = 2;
            break;
        }
        pEm->mpMotion->set(0x1e40, 64);
        pEm->mRno2 = 1;
    case 1:
        se_call(0x143090f, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0x1e41, 64);
            pFree->spd_y = -2.0f;
            pEm->mRno2 = 2;
        }
        break;
    case 2:
        sceVu0CopyVector(pos, pEm->mPos);
        pos[1] += 200.0f;
        floor_check_pos(&DAT_004bd8c0, pos, &height);
        if (pEm->mPos[1] - height <= 10.0f) {
            pEm->mPos[1] = height;
            pEm->mpMotion->set(0x1e42, 64);
            pEm->mRno2 = 3;
            break;
        }
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0x1e41, 64);
        }
        pEm->mPos[1] += pFree->spd_y;
        pFree->spd_y -= 0.25f;
        if (pFree->spd_y < -10.0f) pFree->spd_y = -10.0f;
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mRno2 = 4;
            frame_add_set(pEm->mpMotion, 0, 0);
            if (pEm->mDie_flag != 4) {
                kill_set(&DAT_004e7ce0, (classEMNPC_CORE *)pEm);
                Set_SOR_Dead_blood((classCHARACTER *)pEm, 2);
            }
        }
        break;
    case 4:
        pEm->mCondition2 |= 0x1000000000UL;
        pEm->mMuteki_flag = 0;
        dead_start((classEMNPC_CORE *)pEm);
        break;
    }
}

#endif
