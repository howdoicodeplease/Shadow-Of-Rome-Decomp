// Recovered from c_hit.cpp: world_pos_calc at 0x172fb0, 248 bytes.
// hit points to world space: copy for type 0, matrix for type 1

#ifndef RECOVERED_WORLD_POS_CALC_CPP
#define RECOVERED_WORLD_POS_CALC_CPP

#ifndef RECOVERED_HIT_WORLD_POS_CALC_CPP
#define RECOVERED_HIT_WORLD_POS_CALC_CPP

// Recovered from c_hit.cpp: classHIT::world_pos_calc at 0x172fb0,
// 248 bytes. Places the hit's two points in world space: copied as is for
// type 0, transformed by the hit's matrix for type 1.

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char _pad_0;
    unsigned char type;        // +0x01
    unsigned char _pad_2[6];
    sceVu0FMATRIX* pMtx;       // +0x08
    float* pPos0;              // +0x0c
    float* pPos1;              // +0x10
    unsigned char _pad_14[0xc];
    sceVu0FVECTOR world_pos0;  // +0x20
    sceVu0FVECTOR world_pos1;  // +0x30
};

class classHIT {
public:
    void world_pos_calc(HIT_WORK * pHit_wk);
};

extern sceVu0FVECTOR zero_vec;

void classHIT::world_pos_calc(HIT_WORK * pHit_wk)
{
    switch (pHit_wk->type) {
    case 0:
        sceVu0CopyVector(pHit_wk->world_pos0, pHit_wk->pPos0);
        if (pHit_wk->pPos1) {
            sceVu0CopyVector(pHit_wk->world_pos1, pHit_wk->pPos1);
        } else {
            sceVu0CopyVector(pHit_wk->world_pos1, pHit_wk->pPos0);
        }
        break;
    case 1:
        if (pHit_wk->pPos0) {
            sceVu0ApplyMatrix(pHit_wk->world_pos0, *pHit_wk->pMtx, pHit_wk->pPos0);
        } else {
            sceVu0ApplyMatrix(pHit_wk->world_pos0, *pHit_wk->pMtx, zero_vec);
        }
        if (pHit_wk->pPos1) {
            sceVu0ApplyMatrix(pHit_wk->world_pos1, *pHit_wk->pMtx, pHit_wk->pPos1);
        } else {
            sceVu0ApplyMatrix(pHit_wk->world_pos1, *pHit_wk->pMtx, zero_vec);
        }
        break;
    }
}

#endif

#endif
