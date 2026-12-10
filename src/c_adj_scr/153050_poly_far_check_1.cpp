// Recovered from c_adj_scr.cpp: poly_far_check_1 at 0x153050, 208 bytes.
// group1 clean C with vu0.h Vu0Max3/Vu0Min3 (group3 draft)

#ifndef RECOVERED_POLY_FAR_CHECK_1_CPP
#define RECOVERED_POLY_FAR_CHECK_1_CPP

// poly_far_check_1  0x153050  (208 bytes)
// Rejects a polygon whose x/z bounds are farther than rad from pos. The
// bounds use R5900 max.s/min.s through the vu0.h Vu0Max3/Vu0Min3 helpers.
// Draft by group 3 (build/group3/153050).

#include "include/vu0.h"

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[0x40];
    float mVertex[3][4];           // +0x40
};

int poly_far_check_1(ADJ_SCR_PRIM_POLY3 *pPrim, float *pos, float rad)
{
    float xx;
    float zz;
    float vx_max;
    float vx_min;
    float vz_max;
    float vz_min;

    vx_max = Vu0Max3(&pPrim->mVertex[0][0], &pPrim->mVertex[1][0], &pPrim->mVertex[2][0]);
    vx_min = Vu0Min3(&pPrim->mVertex[0][0], &pPrim->mVertex[1][0], &pPrim->mVertex[2][0]);
    vz_max = Vu0Max3(&pPrim->mVertex[0][2], &pPrim->mVertex[1][2], &pPrim->mVertex[2][2]);
    vz_min = Vu0Min3(&pPrim->mVertex[0][2], &pPrim->mVertex[1][2], &pPrim->mVertex[2][2]);
    xx = pos[0] - rad;
    if (xx > vx_max)
        return 0;
    xx = pos[0] + rad;
    if (xx < vx_min)
        return 0;
    zz = pos[2] - rad;
    if (zz > vz_max)
        return 0;
    zz = pos[2] + rad;
    if (zz < vz_min)
        return 0;
    return 1;
}

#endif
