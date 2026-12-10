// Recovered from em31.cpp: em31_think_around at 0x3a3e80, 644 bytes.
// small clean C

// em31_think_around  0x3a3e80  (644 bytes)
// em31 decides whether to go round its target. While the round timer runs,
// or when it cannot see the target (900 units, 2048/1024 wide), it does
// nothing special (action 9). Close to the player (under 450), with neither
// of the pair already going round and no pair action pending, it looks for
// an indicated area (types 1 to 4) at its position: found, it remembers the
// area, starts the timer and goes round (49 for types 1-2, 51 otherwise).
// Otherwise it picks at random between two round moves, 32 or 33 under 300
// and 32 or 34 under 450, starting the timer; farther away it does nothing.

#ifndef RECOVERED_EM31_THINK_AROUND_CPP
#define RECOVERED_EM31_THINK_AROUND_CPP

#include "include/vu0.h"

class classENEMY_PLOT;
class classWORK_MAN;
class classPLAYER;
struct EMPLOT_INDICATE_AREA_WORK;
class classEMNPC_CORE;

struct GAME_STATE {
    char pad0[9];
    unsigned char m9;               // +0x9
    char pad1[0x1c - 0xa];
    classEMNPC_CORE *mpPartner;     // +0x1c
    EMPLOT_INDICATE_AREA_WORK *mpArea; // +0x20
    char pad2[0x42 - 0x24];
    short mRound_timer;             // +0x42
    char pad3[0x45 - 0x44];
    unsigned char mRound_flag;      // +0x45
    unsigned short mPair_req;       // +0x46
};

struct EM31_FREE {
    char pad0[0x45];
    unsigned char mRound_flag;      // +0x45
    unsigned short mPair_req;       // +0x46
};

class classEMNPC_CORE {
public:
    char pad0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    char pad2[0xb2 - 0xa0];
    short mB2;                      // +0xb2
    char pad3[0x514 - 0xb4];
    classEMNPC_CORE *mpTarget;      // +0x514
    int em_sight_check(float *pos, int dir, float *tgt_pos, float rad, int ang, int ang_y, int flag, unsigned char obstruct);
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classENEMY_PLOT DAT_00556a10;
extern unsigned int DAT_004ec270;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" {
classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
EMPLOT_INDICATE_AREA_WORK *indicate_area_check(classENEMY_PLOT *, float *, int, int);
}
float Vu0_distance(float *, float *);

void em31_think_around(classEMNPC_CORE *pEm)
{
    EMPLOT_INDICATE_AREA_WORK *pEmplot_area;
    classPLAYER *pPl;
    float dist1;
    int i;
    EM31_FREE *pBfw;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    pBfw = (EM31_FREE *)((char *)DAT_004b1f4c->mpPartner + 2464);
    if (DAT_004b1f4c->mRound_timer == 0) {
        if (pEm->em_sight_check(pEm->mPos, pEm->mB2, pEm->mpTarget->mPos, 900.0f, 2048, 1024, 0, 0)) {
            dist1 = Vu0_distance(pEm->mPos, pEm->mpTarget->mPos);
            if (!pBfw->mRound_flag && dist1 < 450.0f && pEm->mpTarget == (classEMNPC_CORE *)pPl &&
                !(DAT_004b1f4c->mPair_req | pBfw->mPair_req)) {
                for (i = 1; i < 5; i++) {
                    if ((pEmplot_area = indicate_area_check(&DAT_00556a10, pEm->mPos, 0, i)) != 0) {
                        DAT_004b1f4c->mpArea = pEmplot_area;
                        DAT_004b1f4c->mRound_flag = 1;
                        DAT_004b1f4c->mRound_timer = 120;
                        if (i < 3)
                            DAT_004b1f4c->m9 = 49;
                        else
                            DAT_004b1f4c->m9 = 51;
                        return;
                    }
                }
            }
            if (dist1 < 300.0f) {
                DAT_004b1f4c->mRound_timer = 120;
                DAT_004b1f4c->m9 = (RAND_STEP() & 1) ? 32 : 33;
            } else if (dist1 < 450.0f) {
                DAT_004b1f4c->mRound_timer = 120;
                DAT_004b1f4c->m9 = (RAND_STEP() & 1) ? 32 : 34;
            } else {
                DAT_004b1f4c->m9 = 9;
            }
        } else {
            DAT_004b1f4c->m9 = 9;
        }
    } else {
        DAT_004b1f4c->m9 = 9;
    }
}

#endif
