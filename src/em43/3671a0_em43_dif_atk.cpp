// Recovered from em43.cpp: em43_dif_atk at 0x3671a0, 3080 bytes.
// em43 dif atk; dead pPl stores make the empty branch blocks; near-check inline takes target ptr

// em43_dif_atk at 0x3671a0, 3080 bytes.

#ifndef RECOVERED_EM43_DIF_ATK_CPP
#define RECOVERED_EM43_DIF_ATK_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classOBJ_MODEL {
public:
    unsigned char pad0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned char pad28[8];
    unsigned long mFlag30;         // +0x30
    unsigned char pad38[0x90 - 0x38];
    sceVu0FVECTOR mPos;            // +0x90
};

class classPLAYER;

struct EM43_FREE {
    sceVu0FVECTOR target;          // +0x00
    classOBJ_MODEL *pParent;       // +0x10
    unsigned char pad1[0x18 - 0x14];
    float dist;                    // +0x18
    float spd;                     // +0x1c
    float back_spd;                // +0x20
    unsigned char pad2[0x32 - 0x24];
    short rot_spd;                 // +0x32
    unsigned char pad34[0x3a - 0x34];
    short m3a;                     // +0x3a
    unsigned char pad3c[0x40 - 0x3c];
    unsigned char m40;             // +0x40
    unsigned char pad41[0x42 - 0x41];
    unsigned char m42;             // +0x42
    unsigned char pad43[0x50 - 0x43];
    unsigned char reaction_allow_flag; // +0x50
    unsigned char pad51[0x60 - 0x51];
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned char pad28[0x90 - 0x28];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char pad0d[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char pad220[0x270 - 0x220];
    short mTimer0;                 // +0x270
    short mTimer1;                 // +0x272
    unsigned char pad274[0x514 - 0x274];
    classOBJ_MODEL *mpTarget;      // +0x514
    unsigned char pad518[0x710 - 0x518];
    unsigned int mCtrl_attr;       // +0x710
    unsigned char pad714[0x720 - 0x714];
    unsigned int mDamage_mask_flag; // +0x720
    unsigned char pad724[0x730 - 0x724];
    signed char mAdj_off_flag;     // +0x730
    unsigned char pad731[0x738 - 0x731];
    unsigned char mEmnpc_rno0;     // +0x738
    unsigned char mEmnpc_rno1;     // +0x739
    unsigned char mEmnpc_rno2;     // +0x73a
    unsigned char mEmnpc_rno3;     // +0x73b
    unsigned char pad73c[0x9a0 - 0x73c];
    signed char mEmnpc_free[96];   // +0x9a0
};

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

extern float DAT_004232f0[];
static inline float SinF(short a) { return DAT_004232f0[(short)a & 0xfff]; }
static inline float CosF(short a) { return DAT_004232f0[((short)a + 0x400) & 0xfff]; }

inline void circle_add(float *pos, float r, short ang)
{
    pos[0] += r * SinF(ang);
    pos[2] += r * CosF(ang);
}

extern "C" float sqrtf(float);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" float FUN_0011f840(float, float);
extern "C" short Dir_move_slowdown(short *, short, short, short);
extern "C" short Calc_homing_dir_y(float *, float *, short, short);
extern "C" void hold_pos_move(classEMNPC_EX *, classOBJ_MODEL *, float *, int, int, int, unsigned char);
extern "C" void com_attack_param_set(classEMNPC_EX *);

static inline unsigned char em43_tgt_near(classEMNPC_EX *pEm, float *tgt)
{
    EM43_FREE *pFree = (EM43_FREE *)pEm->mEmnpc_free;
    short dir;

    dir = (unsigned short)(FUN_0011f840(tgt[0] - pEm->mPos[0], tgt[2] - pEm->mPos[2]) * 651.8986f) & 0xfff;
    pFree->dist = sqrtf((tgt[2] - pEm->mPos[2]) * (tgt[2] - pEm->mPos[2])
                      + (tgt[0] - pEm->mPos[0]) * (tgt[0] - pEm->mPos[0]));
    Dir_move_slowdown(&pEm->mDir_y, dir, 20, 10);
    if (!(pFree->dist <= 350.0f)) {
        return 0;
    }
    return 1;
}

unsigned char em43_dif_atk(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR pos = {0.0f, 0.0f, 0.0f, 1.0f};
    classPLAYER * pPl;
    short dir_y;
    float dist;
    float dist_y;
    EM43_FREE * pFree;
    unsigned char rate;

    pEm->mAdj_off_flag |= 4;
    pFree = (EM43_FREE *)pEm->mEmnpc_free;
    pFree->m42 = 2;
    if (pEm->mpTarget) {
        sceVu0CopyVector(pFree->target, pEm->mpTarget->mPos);
    } else {
        return 1;
    }
    pEm->mCondition |= 0x40000000;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        pFree->target[1] += 230.0f;
        pFree->m40 = 7;
        com_attack_param_init(pEm, 0, 0);
        pEm->mCondition |= 0x80000000UL;
        pEm->mpMotion_spline->set(7681, 80);
        frame_add_set(pEm->mpMotion_spline, 256, 0);
        pEm->mTimer0 = 300;
        pEm->mTimer1 = 0;
        pFree->m3a = RAND_STEP() % 120 + 60;
        pFree->reaction_allow_flag = 0;
        pEm->mEmnpc_rno1++;
        break;
    case 1:
        pFree->target[1] += 150.0f;
        if (pFree->pParent) {
            pFree->dist = sqrtf((pEm->mpTarget->mPos[0] - pFree->pParent->mPos[0]) * (pEm->mpTarget->mPos[0] - pFree->pParent->mPos[0])
                              + (pEm->mpTarget->mPos[2] - pFree->pParent->mPos[2]) * (pEm->mpTarget->mPos[2] - pFree->pParent->mPos[2]));
            if (pEm->mTimer0 <= 0 || !(pFree->dist <= 700.0f)) {
                pEm->mDamage_mask_flag = 0x8000000;
                return 1;
            }
            pEm->mTimer0--;
        }
        if (pFree->m3a) {
            pFree->m3a--;
        } else {
            se_call(0x1343090d, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
            pFree->m3a = RAND_STEP() % 120 + 60;
        }
        pFree->rot_spd = 10;
        if (!em43_tgt_near(pEm, pFree->target)) {
            pEm->mDir_y += Calc_homing_dir_y(pEm->mPos, pEm->mpTarget->mPos, pEm->mDir_y, 20);
            pEm->mDir_y &= 0xfff;
            if (pEm->mpMotion_spline->end_check(0)) {
                pEm->mpMotion_spline->set(6402, 80);
            }
        } else {
            pEm->mTimer0 = 540;
            if (RAND_STEP() & 1) {
                com_attack_param_init(pEm, 0, 0);
                pEm->mpMotion_spline->set(6420, 80);
            } else {
                com_attack_param_init(pEm, 0, 1);
                pEm->mpMotion_spline->set(6421, 80);
            }
            pFree->m40 = 5;
            pEm->mEmnpc_rno2 = RAND_STEP() % 3;
            pEm->mEmnpc_rno1++;
        }
        break;
    case 2:
        dist_y = ABS(pEm->mpTarget->mPos[1] + pos[1] - pEm->mPos[1]);
        pFree->target[1] += 30.0f;
        dist = 40.0f;
        pFree->dist = sqrtf((pFree->target[2] - pEm->mPos[2]) * (pFree->target[2] - pEm->mPos[2])
                          + (pFree->target[0] - pEm->mPos[0]) * (pFree->target[0] - pEm->mPos[0]));
        pos[1] = 40.0f;
        pos[0] = 0.0f;
        if (pFree->dist > 160.0f) {
            pPl = 0;
        } else {
            pos[1] += 80.0f;
        }
        if (pEm->mpTarget->mCondition & 8) {
            if (dist_y < 300.0f && pEm->mTimer1 < 150) {
                pEm->mTimer1++;
            }
        } else if (pEm->mTimer1) {
            pEm->mTimer1--;
        }
        if (dist_y < 300.0f) {
            pEm->mCtrl_attr &= ~8;
            if (pEm->mTimer1 < 120) {
                rate = 30;
            } else if (pEm->mTimer1 < 180) {
                rate = 60;
            } else {
                rate = 90;
            }
        } else {
            rate = 100;
        }
        dir_y = 0;
        switch (pEm->mEmnpc_rno2) {
        case 0:
            rate += 10;
            dir_y += 1536;
            pos[1] += 20.0f;
            break;
        case 1:
            rate += 15;
            dir_y -= 1280;
            pos[1] += 40.0f;
            break;
        default:
            pPl = 0;
            break;
        }
        pos[2] = 0.0f;
        circle_add(pos, dist, dir_y);
        hold_pos_move(pEm, pEm->mpTarget, pos, rate, 1, 255, 1);
        pEm->mDir_y += Calc_homing_dir_y(pEm->mPos, pEm->mpTarget->mPos, pEm->mDir_y, 60);
        pEm->mDir_y &= 0xfff;
        if (pEm->mTimer0) {
            if (pEm->mpTarget->mFlag30 & 0x40) {
                pEm->mTimer0 = 150;
                pEm->mEmnpc_rno1++;
            } else {
                pEm->mTimer0--;
                pEm->mpMotion_spline->end_check(0);
            }
        } else {
            pEm->mpMotion_spline->set(6422, 80);
            pEm->mEmnpc_rno1 = 5;
            return 0;
        }
        if (pEm->mTimer0 < 200) {
            if (pFree->pParent) {
                if (!(sqrtf((pFree->pParent->mPos[0] - pEm->mpTarget->mPos[0]) * (pFree->pParent->mPos[0] - pEm->mpTarget->mPos[0])
                          + (pFree->pParent->mPos[2] - pEm->mpTarget->mPos[2]) * (pFree->pParent->mPos[2] - pEm->mpTarget->mPos[2])) <= 900.0f)) {
                    pEm->mpMotion_spline->set(6422, 80);
                    pEm->mEmnpc_rno1 = 5;
                    return 0;
                }
            }
            com_attack_param_set(pEm);
        } else if (pFree->pParent) {
            if (sqrtf((pFree->pParent->mPos[0] - pEm->mpTarget->mPos[0]) * (pFree->pParent->mPos[0] - pEm->mpTarget->mPos[0])
                    + (pFree->pParent->mPos[2] - pEm->mpTarget->mPos[2]) * (pFree->pParent->mPos[2] - pEm->mpTarget->mPos[2])) < 700.0f) {
                pEm->mTimer0--;
            }
        }
        break;
    case 3:
        pFree->target[1] += 60.0f;
        pEm->mCtrl_attr &= ~8;
        pos[1] = 80.0f;
        pos[0] = 0.0f;
        switch (pEm->mEmnpc_rno2) {
        case 0:
            pos[1] += 20.0f;
            break;
        case 1:
            pos[1] += 40.0f;
            break;
        }
        dir_y = 0;
        pos[2] = 0.0f;
        circle_add(pos, 60.0f, dir_y);
        pEm->mDir_y += Calc_homing_dir_y(pEm->mPos, pEm->mpTarget->mPos, pEm->mDir_y, 20);
        pEm->mDir_y &= 0xfff;
        hold_pos_move(pEm, pEm->mpTarget, pos, 20, 1, 255, 1);
        if (pEm->mTimer0) {
            if (!(pEm->mpTarget->mFlag30 & 0x42)) {
                pEm->mTimer0 = RAND_STEP() % 90;
                pEm->mEmnpc_rno1++;
            } else {
                pEm->mTimer0--;
                pEm->mpMotion_spline->end_check(0);
            }
        } else {
            pEm->mTimer0 = RAND_STEP() % 90;
            pEm->mEmnpc_rno1++;
        }
        break;
    case 4:
        pEm->mCtrl_attr &= ~8;
        pFree->target[1] += 120.0f;
        if (!pEm->mTimer0) {
            pEm->mpMotion_spline->set(6422, 80);
            pEm->mEmnpc_rno1++;
        } else {
            pEm->mTimer0--;
        }
        break;
    case 5:
        pFree->target[1] += 230.0f;
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mCtrl_attr |= 8;
            return 1;
        }
        break;
    }
    return 0;
}

#endif
