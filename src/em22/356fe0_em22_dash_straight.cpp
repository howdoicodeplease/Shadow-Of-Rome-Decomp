// Recovered from em22.cpp: em22_dash_straight at 0x356fe0, 3152 bytes.
// em22 dash straight; pos add inline (dir/spd params); rate if-chain inline in caller

// em22_dash_straight at 0x356fe0, 3152 bytes.

#ifndef RECOVERED_EM22_DASH_STRAIGHT_CPP
#define RECOVERED_EM22_DASH_STRAIGHT_CPP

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
    unsigned char _pad_10[9];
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
    unsigned char _pad_73b[0x9a0 - 0x73b];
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

static inline float SinF(int a) { return DAT_004232f0[a & 0xfff]; }
static inline float CosF(int a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }

static inline void em22_pos_add(float *pos, int dir, float spd)
{
    pos[0] += spd * SinF(dir);
    pos[2] += spd * CosF(dir);
}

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

static inline void em22_attack_init(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree = &pEm->mFree;

    com_attack_param_init(pEm, (pFree->m24 & 0x10) ? 1 : 0, 8);
    pEm->mCom_attack_tame_flag = 1;
}


unsigned char em22_dash_straight(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR sink_ofs;
    EM22_FREE * pFree;
    unsigned char result;
    unsigned short rate;
    short rot;

    pFree = &pEm->mFree;
    pEm->mCondition |= 0x40000000;
    result = 0;
    switch (pEm->mRno3) {
    case 0:
        pFree->m3b = 0;
        pFree->m37 = 0;
        pFree->mpTgt = 0;
        pEm->mAttack_hit_flag = 0;
        if (!(pFree->mDist <= 400.0f)) {
            pFree->m19 = 1;
            pFree->m23 = 0;
            pEm->mpMotion->set(2743, 64);
            pEm->mRno3++;
            break;
        }
        pFree->m19 = 0;
        pFree->m23 = 3;
        com_wep_ex_motion_set(pEm, 4, 112);
        em22_attack_init(pEm);
        pEm->mpMotion->set(0x290abb, 64);
        pEm->mRno3 = 20;
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 60) {
            if (!(pFree->mDist <= 400.0f)) {
                pFree->m19 = 0;
                pFree->m23 = 3;
                pEm->mpMotion->set(2562, 64);
                pEm->mTimer0 = 120;
                pEm->mRno3 = 10;
            } else {
                pEm->mRno3 = 30;
            }
        }
        break;
    case 10:
        pEm->mCondition |= 8;
        if (pEm->mTimer0) {
            pEm->mTimer0--;
            if (pFree->mDist < 350.0f && pEm->mTimer0 < 90) {
                pEm->mCondition |= 0x80000000UL;
                pFree->m19 = 0;
                pEm->mRno3 = 30;
            }
        } else {
            return 1;
        }
        pEm->mpMotion->end_check(0);
        break;
    case 20:
        pEm->mCondition |= 2;
        pFree->m19 = 0;
        pFree->m23 = 3;
        com_wep_ex_motion_set(pEm, 4, 112);
        em22_attack_init(pEm);
        pEm->mpMotion->set(0x290abb, 64);
        pEm->mRno3++;
        break;
    case 21:
        pFree->m19 = 0;
        pEm->mCondition |= 2;
        if (frame_no_get(pEm->mpMotion, 0) > 80) {
            em22_attack_init(pEm);
            pEm->mpMotion->set(0x1e0f3c, 64);
            pEm->mCondition |= 0xc0000000UL;
            pEm->mRno3 = 31;
        }
        break;
    case 30:
        pEm->mCondition |= 0x40000000;
        com_attack_param_init(pEm, (pFree->m24 & 0x10) ? 1 : 0, 8);
        pEm->mCom_attack_tame_flag = 1;
        pEm->mpMotion->set(0x280a3c, 64);
        pFree->m19 = 0;
        pEm->mRno3++;
        break;
    case 31:
        em22_statue_ck(pEm, 460.0f, 512);
        pEm->mRno3++;
    case 32:
        pEm->mCondition |= 0x40000000;
        if (frame_no_get(pEm->mpMotion, 0) > 58) {
            em22_attack_init(pEm);
            pEm->mRno3++;
        }
        break;
    case 33:
        em22_pos_add(pEm->mPos, pEm->mDir_y, pEm->mSpd_z);
        if (frame_no_get(pEm->mpMotion, 0) > 65) {
            em22_attack_init(pEm);
        }
        if (frame_no_get(pEm->mpMotion, 0) > 90) {
            result = 0;
            switch (pEm->mEmnpc_rno2) {
            case 0:
                result = 1;
                break;
            case 1:
            case 2:
                if (pFree->m24 & 0xf) rate = 100;
                else if (pFree->m24 & 0x10) rate = 80;
                else if (pFree->m24 & 0xf00) rate = 50;
                else if (pFree->m24 & 0x1000) rate = 20;
                else rate = 100;
                if ((unsigned int)RAND_STEP() % 100 < rate) {
                    result = 1;
                }
                break;
            }
            if (result) {
                em22_battle_mode_set(pEm, 10);
                return 0;
            }
            pFree->m23 = 0;
            pEm->mSpd_z = 0.0f;
            pEm->mRno3++;
        }
        if ((pFree->m24 & 0x10) && (pEm->mAttack_hit_flag & 0x10)) {
            pEm->mAttack_hit_flag &= ~0x10;
            quake_on(QUAKE, 0, 0, 768, 20);
        }
        if (frame_no_get(pEm->mpMotion, 0) > 64 && (pFree->m24 & 0xf)) {
            if (em22_statue_ck(pEm, 140.0f, 256)) {
                result = 1;
                pFree->m3b = 1;
            }
            if (around_wall_check(pEm, 14, 30.0f, 65)) {
                result = 2;
                pFree->m3b = 2;
            }
            if (result) {
                set_common_vib(&DAT_004b1ba4, DAT_004e6e60->m6c2, 4, 7);
                quake_on(QUAKE, 0, 0, 768, 20);
                if (pEm->mpWeapon[0]) {
                    se_call(0x24bc0600, (unsigned int)pEm->mpWeapon[0], pEm->mpWeapon[0]->mPos, 0, 0, 0);
                    se_call(0x072f0600, (unsigned int)pEm->mpWeapon[0], pEm->mpWeapon[0]->mPos, 0, 0, 0);
                } else {
                    se_call(0x24bc0600, (unsigned int)pEm, (float *)(pEm->mpJnt + 944), 0, 0, 0);
                    se_call(0x072f0600, (unsigned int)pEm, (float *)(pEm->mpJnt + 944), 0, 0, 0);
                }
                if (pFree->mpTgt) {
                    rot = (short)(FUN_0011f840(pEm->mPos[0] - pFree->mpTgt->mPos[0],
                                               pEm->mPos[2] - pFree->mpTgt->mPos[2]) * 651.8986f) & 0xfff;
                    sceVu0CopyVector(sink_ofs, pFree->mpTgt->mPos);
                    sink_ofs[0] += 140.0f * SinF(rot);
                    sink_ofs[2] += 140.0f * CosF(rot);
                    sceVu0CopyVector(pEm->mPos, sink_ofs);
                    pEm->mDir_y = (rot + 1862) & 0xfff;
                }
                pEm->mRno3 = 40;
                return 0;
            }
        }
        com_attack_param_set(pEm);
        break;
    case 34:
        if (frame_no_get(pEm->mpMotion, 0) > 140) {
            pFree->m19 = 1;
            pEm->mRno3++;
        }
    case 35:
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        break;
    case 40:
        pFree->m19 = 0;
        pFree->m23 = 0;
        pEm->mpMotion->set(1341, 64);
        pEm->mTimer0 = 300;
        pEm->mRno3++;
    case 41:
        if (pFree->m3b == 2) {
            pEm->mCondition2 |= 0x1000000000000UL;
        }
        if (pFree->mpTgt && pFree->mpTgt->mLife <= 0) {
            pFree->mpTgt = 0;
            return 1;
        }
        if (pEm->mTimer0) {
            pEm->mTimer0--;
            if (em22_cestvs_ck(pEm, -1)) {
                pEm->mpMotion->set(1342, 64);
                pEm->mRno3++;
            }
        } else {
            pEm->mpMotion->set(1342, 64);
            pEm->mRno3++;
        }
        break;
    case 42:
        if (pFree->m3b == 2) {
            pEm->mCondition2 |= 0x1000000000000UL;
        }
        if (frame_no_get(pEm->mpMotion, 0) > 16) {
            se_call(0x25bc0600, (unsigned int)pEm->mpWeapon[0], pEm->mpWeapon[0]->mPos, 0, 0, 0);
            pEm->mRno3++;
        }
    case 43:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0, 64);
            pEm->mDir_y += 2048;
            pEm->mDir_y &= 0xfff;
            return 1;
        }
        break;
    }
    em22_wep_break_ck(pEm, -5);
    if (pFree->mpTgt && pFree->mpTgt->mLife > 0) {
        em_com_attack_horming(pEm, pFree->mpTgt, 16);
    } else {
        em_com_attack_horming(pEm, pEm->mpTarget, 16);
    }
    return 0;
}

#endif
