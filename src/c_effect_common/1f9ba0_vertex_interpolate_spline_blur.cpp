// Recovered from c_effect_common.cpp: vertex_interpolate_spline_blur at 0x1f9ba0, 852 bytes.

// Recovered from c_effect_common.cpp: classEFFECT::vertex_interpolate_spline_blur at 0x1f9ba0, 852 bytes.
// vertex_interpolate_spline for a blur trail that holds two vertex lists
// back to back: the same spline fill is done for the list at 0 and for the
// list after the first one's mNum + 1 slots. Returns 3 after a fill, or
// the old type.

#ifndef RECOVERED_VERTEX_INTERPOLATE_SPLINE_BLUR_CPP
#define RECOVERED_VERTEX_INTERPOLATE_SPLINE_BLUR_CPP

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
    unsigned int vertex_interpolate_spline_blur(EFC_VTX_HEAD * pVh);
};

#define SPR_DIFF ((float *)0x700003a0)
#define SPR_STEP ((float *)0x700003b0)

unsigned int classEFFECT::vertex_interpolate_spline_blur(EFC_VTX_HEAD * pVh)
{
    unsigned int ctr;
    unsigned int ofs;

    if (pVh->mType == 1) {
        for (ofs = 0, ctr = 0; ctr < 2; ctr++) {
            sceVu0CopyVector(pVh->pVtx[ofs + 3], pVh->pVtx[ofs + 1]);
            Vu0SubVector(SPR_DIFF, pVh->pVtx[ofs + 1], pVh->pVtx[ofs]);
            sceVu0ScaleVector(SPR_STEP, SPR_DIFF, 0.333f);
            Vu0AddVector(pVh->pVtx[ofs + 1], SPR_STEP, pVh->pVtx[ofs]);
            sceVu0ScaleVector(SPR_STEP, SPR_DIFF, 0.666f);
            Vu0AddVector(pVh->pVtx[ofs + 2], SPR_STEP, pVh->pVtx[ofs]);
            pVh->pVtx[ofs + 1][3] = pVh->pVtx[ofs + 2][3] = 1.0f;
            ofs = pVh->mNum + 1;
        }
        return 3;
    }
    if (pVh->mType == 2) {
        for (ofs = 0, ctr = 0; ctr < 2; ctr++) {
            Vu0CopyVectorMove(pVh->pVtx[ofs + 3], pVh->pVtx[ofs + 2]);
            Vu0SubVector(SPR_DIFF, pVh->pVtx[ofs + 1], pVh->pVtx[ofs]);
            sceVu0ScaleVector(SPR_STEP, SPR_DIFF, 0.666f);
            Vu0AddVector(pVh->pVtx[ofs + 1], SPR_STEP, pVh->pVtx[ofs]);
            Vu0SubVector(SPR_DIFF, pVh->pVtx[ofs + 2], pVh->pVtx[ofs + 1]);
            sceVu0ScaleVector(SPR_STEP, SPR_DIFF, 0.333f);
            Vu0AddVector(pVh->pVtx[ofs + 2], SPR_STEP, pVh->pVtx[ofs + 1]);
            pVh->pVtx[ofs + 1][3] = pVh->pVtx[ofs + 2][3] = 1.0f;
            ofs = pVh->mNum + 1;
        }
        return 3;
    }
    return pVh->mType;
}

#endif
