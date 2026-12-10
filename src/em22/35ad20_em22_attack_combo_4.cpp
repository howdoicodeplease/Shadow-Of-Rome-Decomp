// Recovered from em22.cpp: em22_attack_combo_4 at 0x35ad20, 564 bytes.
// em22_attack_combo_4; m24 read via pEm->mFree

// em22_attack_combo_4 at 0x35ad20, 564 bytes.

#ifndef RECOVERED_EM22_ATTACK_COMBO_4_CPP
#define RECOVERED_EM22_ATTACK_COMBO_4_CPP

#include "include/vu0.h"

class classCHARACTER;
class classEMNPC_CORE;
class classSCREEN_EFFECT;
struct VIB_WORK;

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
    unsigned char _pad_10[5];
    unsigned char m15;              // +0x15
    unsigned char _pad_16[3];
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char m23;              // +0x23
    unsigned short m24;             // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char m2c;              // +0x2c
    unsigned char _pad_2d[0x34 - 0x2d];
    unsigned char m34;              // +0x34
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
    unsigned char _pad_0[0x16];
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
    unsigned char m73b;             // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EM22_FREE mFree;                // +0x9a0
};

struct PL_WORK {
    unsigned char _pad_0[0x6c2];
    unsigned char m6c2;
};

extern float DAT_004232f0[];
extern char DAT_004e6980;
extern PL_WORK *DAT_004e6e60;
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned char em22_statue_ck(classEMNPC_EX *, float, short);
extern "C" void quake_on(classSCREEN_EFFECT *, unsigned char, unsigned short, unsigned short, unsigned short);
extern "C" int around_wall_check(classEMNPC_EX *, int, float, int);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, signed char);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" float FUN_0011f840(float, float);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" unsigned char em22_cestvs_ck(classEMNPC_EX *, short);
extern "C" unsigned char em22_wep_break_ck(classEMNPC_EX *, short);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

#define QUAKE ((classSCREEN_EFFECT *)&DAT_004e6980)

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

unsigned char em22_attack_combo_4(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree;

    pFree = &pEm->mFree;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m23 = 1;
        pFree->m19 = 0;
        pEm->mCondition |= 0xc0000000ul;
        com_attack_param_init(pEm, (pEm->mFree.m24 & 0x1000) ? 2 : 0, 22);
        pEm->mCom_attack_tame_flag = 1;
        pEm->mpMotion->set(1334, 64);
        pEm->mAttack_hit_flag = 0;
        pEm->mRno3++;
        break;
    case 1:
    case 2:
        pEm->mCondition |= 0x40000000;
        if (frame_no_get(pEm->mpMotion, 0) > 24) {
            pFree->m15++;
            if (pEm->mRno3 == 2) {
                pFree->m19 = 0;
                com_attack_param_init(pEm, (pEm->mFree.m24 & 0x10) != 0, 23);
                pEm->mCom_attack_tame_flag = 1;
                pEm->mpMotion->set(0x50537, 64);
                pEm->mRno3 = 3;
            } else {
                com_attack_param_init(pEm, (pEm->mFree.m24 & 0x1000) ? 2 : 0, 22);
                pEm->mCom_attack_tame_flag = 1;
                pEm->mpMotion->set(0x50536, 64);
                pEm->mRno3++;
            }
        }
        break;
    case 3:
        if (frame_no_get(pEm->mpMotion, 0) > 50) {
            pFree->m23 = 0;
            pFree->m19 = 1;
            pEm->mRno3++;
        }
        break;
    case 4:
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        break;
    }
    com_attack_param_set(pEm);
    em22_wep_break_ck(pEm, -5);
    em_com_attack_horming(pEm, pEm->mpTarget, 80);
    return 0;
}

#endif
