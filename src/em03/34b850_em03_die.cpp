// Recovered from em03.cpp: em03_die at 0x34b850, 944 bytes.

#ifndef RECOVERED_EM03_DIE_CPP
#define RECOVERED_EM03_DIE_CPP

class classCHARACTER;
class classEMNPC_CORE;
class classENEMY_MAN;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classEMNPC_EX {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char _pad_3[0x16 - 3];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x30 - 0x18];
    unsigned long mCondition2;      // +0x30
    unsigned long m38;              // +0x38
    unsigned char _pad_40[0x90 - 0x40];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x3a6 - 0x220];
    short m3a6;                     // +0x3a6
    unsigned char _pad_3a8[0x6e8 - 0x3a8];
    unsigned int m6e8;              // +0x6e8
    unsigned char _pad_6ec[0x71e - 0x6ec];
    unsigned char mDie_flag;        // +0x71e
    unsigned char _pad_71f[0x75e - 0x71f];
    signed char m75e;               // +0x75e
};

extern classENEMY_MAN DAT_004e7ce0;
extern unsigned char DAT_00551410;
extern int (*DAT_0046fe40[])(classEMNPC_EX *);

extern "C" unsigned int motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void kill_set(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" unsigned int Set_SOR_Dead_blood(classCHARACTER *, unsigned char);
extern "C" void dead_start(classEMNPC_CORE *);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

static inline int chop_motion_check(unsigned char no)
{
    switch (no) {
    case 128:
    case 142:
    case 133:
    case 131:
    case 135:
    case 117:
    case 115:
    case 137:
    case 118:
    case 119:
    case 121:
    case 120:
    case 211:
    case 224:
        return 1;
    }
    return 0;
}

static inline void die_voice(classEMNPC_EX *pEm)
{
    if (!(pEm->m3a6 & 0x8000) && ((pEm->m6e8 & 4) || DAT_00551410)) {
        se_call_setid_com(0x100090f, (unsigned int)pEm, pEm->m1, pEm->m2, pEm->mPos, 0, 0, 0);
        pEm->m3a6 |= 0x8000;
    }
}

void em03_die(classEMNPC_EX *pEm)
{
    pEm->mCondition2 |= 0x400000000UL;
    switch (pEm->mRno2) {
    case 0:
        if (pEm->mDie_flag == 2) {
            pEm->mRno2 = 2;
            break;
        }
        pEm->mRno2 = 1;
        pEm->mRno3 = 0;
    case 1:
        switch (pEm->mRno3) {
        case 0:
            if (pEm->mDie_flag == 4) {
                Human_motion_set(pEm, 21, 10, 64);
                pEm->m3a6 |= 0x8000;
            } else {
                if ((pEm->mCondition2 | pEm->m38) & 8) {
                    if (chop_motion_check(motion_no_get(pEm->mpMotion, 0))) {
                        pEm->mpMotion->set(0xfff1e75, 0x40000);
                    } else {
                        pEm->mpMotion->set(0xfff1e74, 0x40000);
                    }
                } else {
                    pEm->mpMotion->set((pEm->mDie_flag == 0 ? 118 : 227) | 0xa00, 0x40040);
                }
                die_voice(pEm);
            }
            pEm->mRno3++;
        case 1:
            if (pEm->mpMotion->end_check(0)) {
                frame_add_set(pEm->mpMotion, 0, 0);
                pEm->mRno2 = 3;
            }
            break;
        }
        break;
    case 2:
        if (DAT_0046fe40[pEm->m75e](pEm)) {
            pEm->mRno2 = 3;
        }
        break;
    case 3:
        pEm->mRno2 = 4;
        if (pEm->mDie_flag != 4) {
            kill_set(&DAT_004e7ce0, (classEMNPC_CORE *)pEm);
            Set_SOR_Dead_blood((classCHARACTER *)pEm, 0);
        }
        die_voice(pEm);
    case 4:
        dead_start((classEMNPC_CORE *)pEm);
        break;
    }
}

#endif
