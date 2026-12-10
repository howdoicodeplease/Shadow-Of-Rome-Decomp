// Recovered from c_effect_common.cpp: vertex_interpolate_spline at 0x1f9f00, 560 bytes.

#ifndef RECOVERED_VERTEX_INTERPOLATE_SPLINE_CPP
#define RECOVERED_VERTEX_INTERPOLATE_SPLINE_CPP

// Recovered from c_effect_common.cpp: classEFFECT::vertex_interpolate_spline at 0x1f9f00, 560 bytes.
// Turns a short vertex list into a four-point spline. With two points it
// moves the end point to slot 3 and puts points at about one third (0.333) and two thirds (0.666)
// of the way between them. With three points it moves the end point to slot 3
// and puts slot 1 two thirds of the way from point 0 to point 1, then slot 2
// one third of the way from the new slot 1 back towards the old point 2.
// Returns the new point count (3, the last index), or the old count otherwise.

#include "include/vu0.h"

struct EFC_VTX_HEAD {
    unsigned char mNum;            // +0x0
    unsigned char mA;              // +0x1
    unsigned char _pad_2;
    unsigned char mType;           // +0x3
    sceVu0FVECTOR * pVtx;          // +0x4
};

class classEFFECT {
public:
    unsigned int vertex_interpolate_spline(EFC_VTX_HEAD * pVh);
};

#define SPR_DIFF ((float *)0x700003a0)
#define SPR_STEP ((float *)0x700003b0)

unsigned int classEFFECT::vertex_interpolate_spline(EFC_VTX_HEAD * pVh)
{
    if (pVh->mType == 1) {
        sceVu0CopyVector(pVh->pVtx[3], pVh->pVtx[1]);
        Vu0SubVector(SPR_DIFF, pVh->pVtx[1], pVh->pVtx[0]);
        sceVu0ScaleVector(SPR_STEP, SPR_DIFF, 0.333f);
        Vu0AddVector(pVh->pVtx[1], SPR_STEP, pVh->pVtx[0]);
        sceVu0ScaleVector(SPR_STEP, SPR_DIFF, 0.666f);
        Vu0AddVector(pVh->pVtx[2], SPR_STEP, pVh->pVtx[0]);
        pVh->pVtx[1][3] = pVh->pVtx[2][3] = 1.0f;
        return 3;
    }
    if (pVh->mType == 2) {
        sceVu0CopyVector(pVh->pVtx[3], pVh->pVtx[2]);
        Vu0SubVector(SPR_DIFF, pVh->pVtx[1], pVh->pVtx[0]);
        sceVu0ScaleVector(SPR_STEP, SPR_DIFF, 0.666f);
        Vu0AddVector(pVh->pVtx[1], SPR_STEP, pVh->pVtx[0]);
        Vu0SubVector(SPR_DIFF, pVh->pVtx[2], pVh->pVtx[1]);
        sceVu0ScaleVector(SPR_STEP, SPR_DIFF, 0.333f);
        Vu0AddVector(pVh->pVtx[2], SPR_STEP, pVh->pVtx[1]);
        pVh->pVtx[1][3] = pVh->pVtx[2][3] = 1.0f;
        return 3;
    }
    return pVh->mType;
}

#endif
