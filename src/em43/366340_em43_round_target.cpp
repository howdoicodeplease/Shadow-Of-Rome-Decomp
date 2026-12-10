// Recovered from em43.cpp: em43_round_target at 0x366340, 1708 bytes.
// em43_round_target

// em43_round_target at 0x366340, 1708 bytes.

#ifndef RECOVERED_EM43_ROUND_TARGET_CPP
#define RECOVERED_EM43_ROUND_TARGET_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classEMNPC_CORE {
public:
    unsigned char pad0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
};

struct EM43_FREE {
    sceVu0FVECTOR target;          // +0x00
    void *pParent;                 // +0x10
    unsigned char pad1[0x18 - 0x14];
    float dist;                    // +0x18
    float spd;                     // +0x1c
    unsigned char pad2[0x24 - 0x20];
    float base_height;             // +0x24
    float low_height;              // +0x28
    float radius;                  // +0x2c
    short angle;                   // +0x30
    short rot_spd;                 // +0x32
    unsigned char pad2b[0x3d - 0x34];
    unsigned char height_lv;       // +0x3d
    unsigned char pad2c[0x40 - 0x3e];
    unsigned char m40;             // +0x40
    unsigned char pad2d[0x44 - 0x41];
    unsigned char turn_side;       // +0x44
    unsigned char pad2e[0x4c - 0x45];
    short tgt_dir;                 // +0x4c
    unsigned char pad3[0x50 - 0x4e];
    unsigned char reaction_allow_flag; // +0x50
    unsigned char pad4[0x60 - 0x51];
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
    classEMNPC_CORE *mpTarget;     // +0x514
    unsigned char pad518[0x730 - 0x518];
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
#define ABS(x) ((x) < 0 ? -(x) : (x))

extern float DAT_004232f0[];
extern float DAT_004272f0[64];
static inline float SinF(short a) { return DAT_004232f0[(short)a & 0xfff]; }
static inline float CosF(short a) { return DAT_004232f0[((short)a + 0x400) & 0xfff]; }

inline void circle_add(float *pos, float r, short ang)
{
    pos[0] += r * SinF(ang);
    pos[2] += r * CosF(ang);
}

extern "C" float sqrtf(float);
extern "C" int around_wall_check(classEMNPC_EX *, int, float, int);
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_ck(short, short, short);
extern "C" int Dir_move(short *, short, short);

unsigned char em43_round_target(classEMNPC_EX * pEm)
{
    EM43_FREE * pFree;
    float height;
    unsigned int mot_no;
    short dir_y;
    unsigned char height_set_flag;

    pEm->mAdj_off_flag |= 4;
    ((EM43_FREE *)pEm->mEmnpc_free)->reaction_allow_flag = 3;
    ((EM43_FREE *)pEm->mEmnpc_free)->m40 = 7;
    pEm->mCondition |= 2;
    pFree = (EM43_FREE *)pEm->mEmnpc_free;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        pEm->mTimer0 = 0;
        pEm->mTimer1 = 0;
        pEm->mEmnpc_rno1++;
        pEm->mEmnpc_rno2 = 0;
        pEm->mEmnpc_rno3 = 0;
    case 1:
        height_set_flag = 0;
        if (pEm->mTimer0 == 0) {
            if (around_wall_check(pEm, -1, 200.0f, 1)) {
                sceVu0CopyVector(pFree->target, pEm->mpTarget->mPos);
            } else {
                pFree->radius = 650.0f + 200.0f * DAT_004272f0[RAND_STEP() & 0x3f];
                pFree->angle += (short)(RAND_STEP() % 20 + 15);
                sceVu0CopyVector(pFree->target, pEm->mpTarget->mPos);
                circle_add(pFree->target, pFree->radius, pFree->angle);
            }
            height_set_flag = 1;
            pEm->mTimer0 = 5;
        } else {
            pEm->mTimer0--;
        }
        if (pEm->mTimer1 == 0) {
            switch (RAND_STEP() % 3) {
            case 0:
                break;
            case 1:
                if (pFree->height_lv < 2) pFree->height_lv++;
                break;
            case 2:
                if (pFree->height_lv > 1) pFree->height_lv--;
                break;
            }
            height_set_flag = 1;
            pEm->mTimer1 = RAND_STEP() % 120 + 240;
        } else {
            pEm->mTimer1--;
        }
        if (height_set_flag) {
            switch (pFree->height_lv) {
            case 0: height = 400.0f; break;
            case 1: height = 500.0f; break;
            case 2: height = 600.0f; break;
            case 3: height = 400.0f; break;
            }
            pFree->target[1] = pFree->base_height + height;
        }
        pFree->tgt_dir = (short)(FUN_0011f840(pFree->target[0] - pEm->mPos[0], pFree->target[2] - pEm->mPos[2]) * 651.8986f);
        pFree->tgt_dir &= 0xfff;
        switch (pEm->mEmnpc_rno3) {
        case 0:
            dir_y = (short)Dir_ck(pEm->mDir_y, pFree->tgt_dir, 512);
            pFree->dist = sqrtf((pFree->target[2] - pEm->mPos[2]) * (pFree->target[2] - pEm->mPos[2]) +
                                (pFree->target[0] - pEm->mPos[0]) * (pFree->target[0] - pEm->mPos[0]));
            height = ABS(pFree->target[1] - pEm->mPos[1]);
            if (pEm->mPos[1] < pFree->base_height + pFree->low_height || height / pFree->dist > 3.0f) {
                mot_no = 0;
                pFree->rot_spd = 32;
                pFree->spd = 3.0f;
                pEm->mEmnpc_rno3 = 1;
            } else if (!dir_y) {
                if (ABS(pFree->rot_spd) < 11) {
                    if (pFree->turn_side != 0) {
                        mot_no = 2;
                    } else {
                        mot_no = 1;
                        pFree->turn_side = 2;
                    }
                } else {
                    mot_no = 1;
                    pFree->turn_side = 2;
                }
                pFree->spd = 1.0f;
                pFree->rot_spd = 10;
                pEm->mEmnpc_rno3 = 1;
            } else if (ABS(pFree->rot_spd) < 11) {
                if (dir_y > 0) {
                    pFree->rot_spd = -13;
                    mot_no = 3;
                    pEm->mEmnpc_rno3 = 2;
                } else {
                    mot_no = 4;
                    pFree->rot_spd = 13;
                    pEm->mEmnpc_rno3 = 2;
                }
                pFree->spd = 0.5f;
            } else {
                mot_no = 1;
                pFree->rot_spd = 10;
                pEm->mEmnpc_rno3 = 1;
                pFree->turn_side = 1;
                pFree->spd = 1.0f;
            }
            pEm->mpMotion_spline->set(mot_no | 0x1e00, 80);
            break;
        case 1:
            Dir_move(&pEm->mDir_y, pFree->tgt_dir, pFree->rot_spd);
            if (pEm->mpMotion_spline->end_check(0))
                pEm->mEmnpc_rno3 = 0;
            break;
        case 2:
            pEm->mDir_y += pFree->rot_spd;
            if (pEm->mpMotion_spline->end_check(0))
                pEm->mEmnpc_rno3 = 0;
            break;
        }
        break;
    }
    return 0;
}

#endif
