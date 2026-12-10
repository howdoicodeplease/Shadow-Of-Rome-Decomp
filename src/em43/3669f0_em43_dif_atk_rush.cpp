// Recovered from em43.cpp: em43_dif_atk_rush at 0x3669f0, 1964 bytes.
// em43_dif_atk_rush

// em43_dif_atk_rush at 0x3669f0, 1964 bytes.

#ifndef RECOVERED_EM43_DIF_ATK_RUSH_CPP
#define RECOVERED_EM43_DIF_ATK_RUSH_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classEMNPC_CORE {
public:
    unsigned char pad0[0x30];
    unsigned long mFlag30;         // +0x30
    unsigned char pad38[0x90 - 0x38];
    sceVu0FVECTOR mPos;            // +0x90
};

struct EM43_FREE {
    sceVu0FVECTOR target;          // +0x00
    void *pParent;                 // +0x10
    unsigned char pad1[0x18 - 0x14];
    float dist;                    // +0x18
    float spd;                     // +0x1c
    float back_spd;                // +0x20
    unsigned char pad2[0x32 - 0x24];
    short rot_spd;                 // +0x32
    unsigned char pad2c[0x40 - 0x34];
    unsigned char m40;             // +0x40
    unsigned char pad2d[0x42 - 0x41];
    unsigned char m42;             // +0x42
    unsigned char pad2e[0x50 - 0x43];
    unsigned char reaction_allow_flag; // +0x50
    unsigned char pad4[0x60 - 0x51];
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char pad0d[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char pad220[0x270 - 0x220];
    short mTimer0;                 // +0x270
    short mTimer1;                 // +0x272
    unsigned char pad274[0x514 - 0x274];
    classEMNPC_CORE *mpTarget;     // +0x514
    unsigned char pad518[0x71d - 0x518];
    unsigned char m71d;            // +0x71d
    unsigned char pad71e[0x730 - 0x71e];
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

extern float DAT_004232f0[];
extern float DAT_004d3ab0[4][4];
extern classEMNPC_CORE *DAT_004e6e60;
static inline float SinF(short a) { return DAT_004232f0[(short)a & 0xfff]; }
static inline float CosF(short a) { return DAT_004232f0[((short)a + 0x400) & 0xfff]; }

inline void circle_add(float *pos, float r, short ang)
{
    pos[0] += r * SinF(ang);
    pos[2] += r * CosF(ang);
}

extern "C" float sqrtf(float);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_ck(short, short, short);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int around_wall_check(classEMNPC_EX *, int, float, int);
extern "C" int Dir_move_diff(short *, short, short, int);

unsigned char em43_dif_atk_rush(classEMNPC_EX * pEm)
{
    EM43_FREE * pFree;
    sceVu0FVECTOR pos;
    short tgt_dir;

    pEm->mAdj_off_flag |= 4;
    pFree = (EM43_FREE *)pEm->mEmnpc_free;
    if (!pEm->mpTarget && pEm->mEmnpc_rno1) return 1;
    pFree->m42 = 2;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        pFree->m40 = 7;
        pEm->mpTarget = DAT_004e6e60;
        pFree->reaction_allow_flag = 0;
        se_call(0x1343090d, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        pFree->dist = sqrtf((pEm->mPos[0] - pEm->mpTarget->mPos[0]) * (pEm->mPos[0] - pEm->mpTarget->mPos[0]) +
                            (pEm->mPos[2] - pEm->mpTarget->mPos[2]) * (pEm->mPos[2] - pEm->mpTarget->mPos[2]));
        pEm->mpMotion_spline->set(0x1e00, 80);
        com_attack_param_init(pEm, 0, 2);
        pEm->mTimer0 = 600;
        pFree->spd = 5.0f;
        pFree->rot_spd = 20;
        pEm->mEmnpc_rno1++;
        break;
    case 1:
        if (pEm->mpTarget->mFlag30 & 8) return 1;
        if (pEm->mTimer0) {
        pFree->target[1] = pEm->mpTarget->mPos[1] + 300.0f;
        tgt_dir = (short)(FUN_0011f840(pEm->mpTarget->mPos[0] - pEm->mPos[0], pEm->mpTarget->mPos[2] - pEm->mPos[2]) * 651.8986f);
        if (!Dir_ck(pEm->mDir_y, tgt_dir, 47)) {
            pFree->dist = sqrtf((pEm->mPos[0] - pEm->mpTarget->mPos[0]) * (pEm->mPos[0] - pEm->mpTarget->mPos[0]) +
                                (pEm->mPos[2] - pEm->mpTarget->mPos[2]) * (pEm->mPos[2] - pEm->mpTarget->mPos[2]));
            if (pFree->dist < 700.0f) {
                sceVu0CopyVector(pos, pEm->mPos);
                pos[3] = 50.0f;
                if (!(Vu0ViewClipFlagNeg(DAT_004d3ab0, pos) & 0xf0)) {
                    pEm->mpMotion_spline->set(7702, 80);
                    pFree->rot_spd = 90;
                    pEm->mEmnpc_rno1++;
                }
            }
        }
        pEm->mTimer0--;
        } else {
            return 1;
        }
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 50) {
            pFree->m40 = 5;
            pEm->mpMotion_spline->set(2583, 80);
            pFree->rot_spd = 20;
            pEm->mEmnpc_rno1++;
        }
        break;
    case 3:
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 35) {
            pFree->rot_spd = 10;
            pEm->mTimer0 = 0;
            pEm->mEmnpc_rno1++;
        }
        break;
    case 4:
        if (pEm->mTimer0 == 0) {
            if (around_wall_check(pEm, -1, 200.0f, 1)) {
                circle_add(pEm->mPos, pFree->back_spd, pEm->mDir_y);
                pEm->mpMotion_spline->set(7686, 80);
                pFree->rot_spd = 0;
                pEm->mEmnpc_rno1 = 6;
            }
            pEm->mTimer0 = RAND_STEP() % 5 + 5;
        } else {
            pEm->mTimer0--;
        }
        if (pEm->mpMotion_spline->end_check(0)) {
            pFree->dist = sqrtf((pEm->mPos[0] - pEm->mpTarget->mPos[0]) * (pEm->mPos[0] - pEm->mpTarget->mPos[0]) +
                                (pEm->mPos[2] - pEm->mpTarget->mPos[2]) * (pEm->mPos[2] - pEm->mpTarget->mPos[2]));
            if (pFree->dist < 500.0f) pFree->back_spd = -5.0f;
            pEm->mpMotion_spline->set(7704, 80);
            pEm->m71d = 0;
            pFree->rot_spd = 5;
            pEm->mEmnpc_rno1++;
        }
        break;
    case 5:
        if (pEm->mTimer0 == 0) {
            if (around_wall_check(pEm, -1, 200.0f, 1)) {
                circle_add(pEm->mPos, pFree->back_spd, pEm->mDir_y);
                pEm->mpMotion_spline->set(7686, 80);
                pFree->rot_spd = 0;
                pEm->mEmnpc_rno1 = 6;
            }
            pEm->mTimer0 = RAND_STEP() % 5 + 5;
        } else {
            pEm->mTimer0--;
        }
        if (pEm->mpMotion_spline->end_check(0) || (pEm->m71d & 0x10)) {
            circle_add(pEm->mPos, pFree->back_spd, pEm->mDir_y);
            pEm->mpMotion_spline->set(7686, 80);
            pFree->rot_spd = 0;
            pEm->mEmnpc_rno1++;
        }
    case 6:
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mpMotion_spline->set(2, 80);
            pEm->mDir_y += 2048;
            pEm->mDir_y &= 0xfff;
            pEm->mEmnpc_rno1++;
        }
        break;
    case 7:
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mpMotion_spline->set(0x1e00, 80);
            return 1;
        }
        break;
    }
    tgt_dir = (short)(FUN_0011f840(pEm->mpTarget->mPos[0] - pEm->mPos[0], pEm->mpTarget->mPos[2] - pEm->mPos[2]) * 651.8986f);
    tgt_dir &= 0xfff;
    Dir_move_diff(&pEm->mDir_y, tgt_dir, pFree->rot_spd, 2);
    com_attack_param_set(pEm);
    return 0;
}

#endif
