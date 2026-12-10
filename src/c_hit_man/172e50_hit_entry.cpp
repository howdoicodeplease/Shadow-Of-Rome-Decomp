// Recovered from c_hit_man.cpp: hit_entry at 0x172e50, 308 bytes.
// hit entry

// Recovered from c_hit_man.cpp: classHIT_MAN::hit_entry at 0x172e50, 308 bytes.
// Queues every active hit work of a classHIT for this frame's hit checks.
// Each one gets a queue slot (up to 64), has its per-frame hit
// result fields cleared and its world position computed; unless status bit 1
// is set, the new world positions are also copied to the previous ones.
// Returns how many works were queued (0 if the classHIT has none).

#ifndef RECOVERED_HIT_ENTRY_CPP
#define RECOVERED_HIT_ENTRY_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[2];
    unsigned char mStatus;          // +0x3
    unsigned char _pad_4[0x1c];
    sceVu0FVECTOR world_pos0;            // +0x20
    sceVu0FVECTOR world_pos1;            // +0x30
    sceVu0FVECTOR old_world_pos0;        // +0x40
    sceVu0FVECTOR old_world_pos1;        // +0x50
    unsigned char _pad_60[6];
    short m66;                 // +0x66
    unsigned char _pad_68[2];
    short m6a;               // +0x6a
    unsigned char _pad_6c[2];
    short m6e;              // +0x6e
    unsigned char _pad_70[8];
    unsigned long m78;        // +0x78
    unsigned char _pad_80[4];
    short m84;               // +0x84
    unsigned char _pad_86[2];
    int m88;                  // +0x88
    unsigned char _pad_8c[0x34];
};

class classHIT {
public:
    int mWork_num;                  // +0x0
    HIT_WORK *mpWork_adr;           // +0x4
    classOBJ_MODEL *mpParent;       // +0x8

    void world_pos_calc(HIT_WORK *pHit_wk);
};

struct HIT_WORK_QUE {
    classHIT *pHit;                 // +0x0
    HIT_WORK *pHit_wk;              // +0x4
};

class classHIT_MAN {
public:
    signed char mQue_entry_num;     // +0x0
    signed char mRelation_weapon_type; // +0x1

    int hit_entry(classHIT *pHit);
};

extern HIT_WORK_QUE DAT_004e6e80[64];

int classHIT_MAN::hit_entry(classHIT *pHit)
{
    HIT_WORK_QUE *pQue;
    HIT_WORK *pHit_wk;
    int entry_num;
    int cnt;

    pHit_wk = pHit->mpWork_adr;
    entry_num = 0;
    if (pHit_wk == 0) {
        return 0;
    }
    for (cnt = 0; cnt < pHit->mWork_num; cnt++, pHit_wk++) {
        if (mQue_entry_num >= 64) {
            return entry_num;
        }
        if (pHit_wk->mFlag) {
            pQue = &DAT_004e6e80[mQue_entry_num];
            pQue->pHit = pHit;
            pQue->pHit_wk = pHit_wk;
            pHit_wk->m66 = 0;
            pHit_wk->m6a = 0;
            pHit_wk->m84 = 0;
            pHit_wk->m6e = 0;
            pHit_wk->m78 = 0;
            pHit_wk->m88 = 0;
            pHit->world_pos_calc(pHit_wk);
            if (!(pHit_wk->mStatus & 2)) {
                Vu0CopyVector(pHit_wk->old_world_pos0, pHit_wk->world_pos0);
                Vu0CopyVectorMove(pHit_wk->old_world_pos1, pHit_wk->world_pos1);
            }
            pHit_wk->mStatus |= 1;
            entry_num++;
            mQue_entry_num++;
        }
    }
    return entry_num;
}

#endif
