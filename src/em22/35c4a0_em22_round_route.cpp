// Recovered from em22.cpp: em22_round_route at 0x35c4a0, 636 bytes.
// em22_round_route

#ifndef RECOVERED_EM22_ROUND_ROUTE_CPP
#define RECOVERED_EM22_ROUND_ROUTE_CPP

// Recovered from em22.cpp: em22_round_route at 0x35c4a0, 636 bytes. The
// em22 enemy circling round to its target along the route. It starts at
// the node nearest the target, or the one nearest itself when the way to
// that node is blocked, and walks. Within 60 units of a node it moves on
// to the next. Every 10 frames, and at each new node, it checks for a
// clear line to the target and stops when there is one. Returns 1 when it
// is done (no target, no node, or a clear line).

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classENEMY_PLOT;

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

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;              // +0x90
};

struct EM22_FREE {
    unsigned char _pad_0[0x19];
    unsigned char m19;               // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char m23;               // +0x23
    unsigned char _pad_24[0x30 - 0x24];
    EMPLOT_EMR_NODE_WORK * pNode;    // +0x30
    unsigned char _pad_34[0x37 - 0x34];
    unsigned char m37;               // +0x37
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;                    // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_BASE * mpMotion;           // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                         // +0x270
    unsigned char _pad_272[0x514 - 0x272];
    classOBJ_MODEL * mpTarget;             // +0x514
    unsigned char _pad_518[0x9a0 - 0x518];
    EM22_FREE mFree;                       // +0x9a0
};

extern classENEMY_PLOT DAT_00556a10;
extern classADJ_SCR_MAN DAT_004c8a60;

extern "C" float sqrtf(float);
extern "C" EMPLOT_EMR_NODE_WORK * emr_near_node_get(classENEMY_PLOT *, float *, int);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" EMPLOT_EMR_NODE_WORK * emr_next_node_get(classENEMY_PLOT *, EMPLOT_EMR_NODE_WORK *);
// atan2 of x over z.
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_move(short *, short, short);

unsigned char em22_round_route(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree = &pEm->mFree;
    float dist;
    short dir;
    bool result;

    pEm->mCondition |= 2;
    if (!pEm->mpTarget) {
        return 1;
    }
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m23 = 0;
        pFree->pNode = emr_near_node_get(&DAT_00556a10, pEm->mpTarget->mPos, 0);
        if (Adj_scr_line_check(&DAT_004c8a60, 1, pFree->pNode->pos, pEm->mPos, 0, 0) & 1) {
            pFree->pNode = emr_near_node_get(&DAT_00556a10, pEm->mPos, 0);
        }
        pFree->m19 = 1;
        pEm->mpMotion->set(2562, 64);
        pEm->mTimer0 = 10;
        pEm->mRno3++;
    case 1:
        result = false;
        if (pEm->mTimer0) {
            pEm->mTimer0--;
        } else {
            result = true;
        }
        if (!pFree->pNode) {
            return 1;
        }
        dist = sqrtf((pFree->pNode->pos[0] - pEm->mPos[0]) * (pFree->pNode->pos[0] - pEm->mPos[0])
                   + (pFree->pNode->pos[2] - pEm->mPos[2]) * (pFree->pNode->pos[2] - pEm->mPos[2]));
        if (dist < 60.0f) {
            pFree->pNode = emr_next_node_get(&DAT_00556a10, pFree->pNode);
            result = true;
        }
        if (result) {
            if ((bool)!Adj_scr_line_check(&DAT_004c8a60, 1, pEm->mpTarget->mPos, pEm->mPos, 0, 0) & 1) {
                return 1;
            }
        }
        dir = 651.8986f * FUN_0011f840(pFree->pNode->pos[0] - pEm->mPos[0], pFree->pNode->pos[2] - pEm->mPos[2]);
        Dir_move(&pEm->mDir_y, dir, 128);
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(2562, 64);
        }
        break;
    }
    return 0;
}

#endif
