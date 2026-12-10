// Recovered from em42.cpp: em42_lock_on_priolity_set at 0x3917b0, 448 bytes.
// em42_lock_on_priolity_set: u8[4] initializer in sdata (threshold 8), declared after the first call

#ifndef RECOVERED_EM42_LOCK_ON_PRIOLITY_SET_CPP
#define RECOVERED_EM42_LOCK_ON_PRIOLITY_SET_CPP

// em42_lock_on_priolity_set (0x3917b0): orders em42's five hit parts by
// their distance to the player and gives the four nearest falling lock-on
// priorities (the rest get the lowest).

#include "include/vu0.h"

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;                 // +0x90
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, float (*)[4]);
};

class classOBJ_MODEL;

class HIT_WORK {
public:
    unsigned char _pad_0[0x20];
    sceVu0FVECTOR pos0_world;           // +0x20
    sceVu0FVECTOR pos1_world;           // +0x30
};

class classHIT {
public:
    unsigned char _pad_0[0xc];
    HIT_WORK *get_hit_work_adr(int);
};

class classLOCKON {
public:
    unsigned char _pad_0[0xc];
    void lockon_work_set(int, unsigned char, unsigned char, float (*)[4][4], float (*)[4], float);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x430];
    classHIT mHit;                      // +0x430
    classLOCKON mLockon;                // +0x43c
};

struct EM42_LOCKON_INIT {
    unsigned char attr;
    unsigned char _pad_1[3];
};

extern classWORK_MAN Work_man __attribute__((section(".data")));
extern EM42_LOCKON_INIT em42_lockon_init_tbl[] __attribute__((section(".data")));

float Vu0_distance(float *, float *);

void em42_lock_on_priolity_set(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl;
    HIT_WORK *pHit_wk;
    sceVu0FVECTOR vec;
    short prio[5];
    float dist[5];
    int i;
    int j;
    int swap;

    pPl = Work_man.get_pl_work_adr(0, 0);
    unsigned char lockon_prio_tbl[4] = {0, 1, 2, 3};
    for (i = 0; i < 5; i++) {
        pHit_wk = pEm->mHit.get_hit_work_adr(i);
        prio[i] = i;
        sceVu0AddVector(vec, pHit_wk->pos0_world, pHit_wk->pos1_world);
        sceVu0DivVector(vec, vec, 2.0f);
        dist[i] = Vu0_distance(pPl->mPos, vec);
    }
    for (i = 4; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (dist[j] > dist[j + 1]) {
                float f = dist[j];
                swap = prio[j];
                dist[j] = dist[j + 1];
                prio[j] = prio[j + 1];
                dist[j + 1] = f;
                prio[j + 1] = swap;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        pHit_wk = pEm->mHit.get_hit_work_adr(prio[i]);
        pEm->mLockon.lockon_work_set(prio[i], em42_lockon_init_tbl[prio[i]].attr,
                                     i < 4 ? lockon_prio_tbl[i] : 3, 0,
                                     &pHit_wk->pos0_world, 10000.0f);
    }
}

#endif
