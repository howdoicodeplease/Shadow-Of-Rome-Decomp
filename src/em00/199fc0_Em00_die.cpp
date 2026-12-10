// Recovered from em00.cpp: Em00_die at 0x199fc0, 1284 bytes.

#ifndef RECOVERED_EM00_DIE_CPP
#define RECOVERED_EM00_DIE_CPP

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

class classEMNPC_EX {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char _pad_3[0x16 - 3];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x28 - 0x18];
    unsigned long m28;              // +0x28
    unsigned long mCondition2;      // +0x30
    unsigned long m38;              // +0x38
    unsigned char _pad_40[0x90 - 0x40];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x3a6 - 0x220];
    short m3a6;                     // +0x3a6
    unsigned char _pad_3a8[0x460 - 0x3a8];
    unsigned long m460;             // +0x460
    unsigned char _pad_468[0x4c8 - 0x468];
    signed char m4c8;               // +0x4c8
    unsigned char _pad_4c9[0x51c - 0x4c9];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x6e8 - 0x524];
    unsigned int m6e8;              // +0x6e8
    unsigned char _pad_6ec[0x71e - 0x6ec];
    unsigned char mDie_flag;        // +0x71e
    unsigned char _pad_71f[0x75e - 0x71f];
    signed char m75e;               // +0x75e
};

extern classENEMY_MAN DAT_004e7ce0;
extern unsigned char DAT_00551410;
extern int (*DAT_0042c140[])(classEMNPC_EX *);
extern unsigned int DAT_0042c160[];
extern unsigned int DAT_0042c1a0[];
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 =     ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" unsigned int motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void kill_set(classENEMY_MAN *, classEMNPC_CORE *);
extern "C" unsigned int Set_SOR_Dead_blood(classCHARACTER *, unsigned char);
extern "C" void dead_start(classEMNPC_CORE *);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

static inline int chop_motion_check(unsigned char no)
{
    switch (no) {
    case 128:
    case 142:
    case 131:
    case 135:
    case 117:
    case 115:
    case 119:
    case 121:
    case 120:
    case 137:
    case 118:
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

void Em00_die(classEMNPC_EX *pEm)
{
    unsigned int no;

    pEm->mCondition2 |= 0x400000000UL;
    switch (pEm->mRno2) {
    case 0:
        if (pEm->mDie_flag == 5) {
            kill_set(&DAT_004e7ce0, (classEMNPC_CORE *)pEm);
            pEm->mRno2 = 4;
            break;
        }
        if (pEm->mDie_flag == 2) {
            pEm->mRno2 = 2;
            break;
        }
        if (pEm->m460 & 1) {
            se_call(0x4530b00, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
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
                    if (!(pEm->m28 & 1) || pEm->m4c8) {
                        no = DAT_0042c160[RAND_STEP() & 15];
                        pEm->mpMotion->set(no | 0xf00, 0x40040);
                    } else {
                        no = DAT_0042c1a0[RAND_STEP() & 15];
                        pEm->mpMotion->set(no | 0xf00, 0x40040);
                    }
                    if (no == 226) {
                        if (pEm->mpWeapon[0]) throw_param_set(pEm->mpWeapon[0], 3, 0);
                        if (pEm->mpWeapon[1]) throw_param_set(pEm->mpWeapon[1], 4, 0);
                    }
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
        if (DAT_0042c140[pEm->m75e](pEm)) {
            pEm->mRno2 = 3;
        }
        break;
    case 3:
        pEm->mRno2 = 4;
        if (pEm->mDie_flag != 4) {
            kill_set(&DAT_004e7ce0, (classEMNPC_CORE *)pEm);
            Set_SOR_Dead_blood((classCHARACTER *)pEm, 1);
        }
        die_voice(pEm);
    case 4:
        dead_start((classEMNPC_CORE *)pEm);
        break;
    }
}

#endif
