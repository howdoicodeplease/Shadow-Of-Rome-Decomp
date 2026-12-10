// Recovered from em_human_func.cpp: Human_dst_away_check at 0x254250, 124 bytes.
// libvu0 calls plus EE quadword copy through include/vu0.h

#ifndef RECOVERED_HUMAN_DST_AWAY_CHECK_CPP
#define RECOVERED_HUMAN_DST_AWAY_CHECK_CPP

#include "include/vu0.h"
class classEMNPC_EX { public: char pad[144]; sceVu0FVECTOR pos; };
class classEM_CONTROLLER { public: char pad[2954]; signed char mDst_away; };
int Human_dst_away_check(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl, float* dst, float* base_dst)
{
    sceVu0FVECTOR vec;
    if (pCtrl->mDst_away == 0) {
        sceVu0CopyVector(dst, base_dst);
        return 0;
    }
    sceVu0SubVector(vec, base_dst, pEm->pos);
    sceVu0ScaleVector(vec, vec, -1.0f);
    sceVu0AddVector(dst, pEm->pos, vec);
    return 1;
}

#endif
