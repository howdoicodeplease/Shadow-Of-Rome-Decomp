// Recovered from em43.cpp: em43_appear at 0x3660f0, 588 bytes.
// em43_appear

#ifndef RECOVERED_EM43_APPEAR_CPP
#define RECOVERED_EM43_APPEAR_CPP

// Recovered from em43.cpp: em43_appear at 0x3660f0, 588 bytes. The em43
// enemy's entrance. The first frame picks the route node nearest to it and
// aims 180 units above it, then starts the appear motion (the armed one if
// it holds a weapon). Then it loops that motion and, within 60 units of
// the target across the ground, moves on to the next node; it turns toward
// the target. Returns 1 when the route runs out of nodes.

#include "include/vu0.h"

class classENEMY_PLOT;
class classWEAPON;

struct EMPLOT_EMR_NODE_WORK {
    unsigned char _pad_0[0x20];
    sceVu0FVECTOR pos;               // +0x20
};

class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct EM43_FREE {
    sceVu0FVECTOR target;            // +0x00
    unsigned char _pad_10[4];
    EMPLOT_EMR_NODE_WORK * pNode;    // +0x14
    unsigned char _pad_18[4];
    float spd_y_max;                 // +0x1c
    unsigned char _pad_20[0x32 - 0x20];
    short dir_spd;                   // +0x32
    unsigned char _pad_34[0x4c - 0x34];
    short dir_y;                     // +0x4c
    unsigned char _pad_4e[2];
    unsigned char m50;               // +0x50
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;                    // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_BASE * mpMotion;           // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x739 - 0x524];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM43_FREE mFree;                       // +0x9a0
};

extern classENEMY_PLOT DAT_00556a10;

extern "C" EMPLOT_EMR_NODE_WORK * emr_nearest_node_get(classENEMY_PLOT *, float *);
extern "C" EMPLOT_EMR_NODE_WORK * emr_next_node_get(classENEMY_PLOT *, EMPLOT_EMR_NODE_WORK *);
extern "C" float sqrtf(float);
// atan2 of x over z.
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_move(short *, short, short);

inline unsigned int em43_wep_mot(classEMNPC_EX * pEm)
{
    if (pEm->mpWeapon[0] || pEm->mpWeapon[1]) {
        return 16;
    }
    return 0;
}

unsigned char em43_appear(classEMNPC_EX * pEm)
{
    EM43_FREE * pFree = &pEm->mFree;
    unsigned int mot_no;
    float dist;

    switch (pEm->mEmnpc_rno1) {
    case 0:
        pFree->m50 = 0;
        pFree->pNode = emr_nearest_node_get(&DAT_00556a10, pEm->mPos);
        if (pFree->pNode) {
            sceVu0CopyVector(pFree->target, pFree->pNode->pos);
            pFree->target[1] += 180.0f;
            pFree->spd_y_max = 3.0f;
        } else {
            return 1;
        }
        mot_no = em43_wep_mot(pEm);
        pFree->dir_spd = 128;
        pEm->mpMotion->set(mot_no | 0x1e00, 64);
        pEm->mEmnpc_rno1++;
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            mot_no = em43_wep_mot(pEm);
            pEm->mpMotion->set(mot_no | 0x1e00, 64);
        }
        dist = sqrtf((pFree->target[2] - pEm->mPos[2]) * (pFree->target[2] - pEm->mPos[2])
                   + (pFree->target[0] - pEm->mPos[0]) * (pFree->target[0] - pEm->mPos[0]));
        if (dist < 60.0f) {
            pFree->pNode = emr_next_node_get(&DAT_00556a10, pFree->pNode);
            if (!pFree->pNode) {
                return 1;
            }
            sceVu0CopyVector(pFree->target, pFree->pNode->pos);
            pFree->target[1] += 180.0f;
        }
        pFree->dir_y = (short)(651.8986f * FUN_0011f840(pFree->target[0] - pEm->mPos[0], pFree->target[2] - pEm->mPos[2]));
        Dir_move(&pEm->mDir_y, pFree->dir_y, pFree->dir_spd);
        break;
    }
    return 0;
}

#endif
