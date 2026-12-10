// Recovered from c_effect_common.cpp: vertex_move at 0x1fa130, 760 bytes.

// Recovered from c_effect_common.cpp: classEFFECT::vertex_move at 0x1fa130, 760 bytes.

#ifndef RECOVERED_VERTEX_MOVE_CPP
#define RECOVERED_VERTEX_MOVE_CPP

#include "include/vu0.h"

struct EFC_VTX_HEAD {
    unsigned char mNum;            // +0x0
    unsigned char mA;              // +0x1
    unsigned char _pad_2;
    unsigned char mType;           // +0x3
    sceVu0FVECTOR * pVtx;          // +0x4
    unsigned char mReset;          // +0x8
    unsigned char mSpline;         // +0x9
    unsigned char mDraw;           // +0xa
};

class classEFFECT {
public:
    unsigned char _pad_0[56];
    EFC_VTX_HEAD * mpData;         // +0x38
    unsigned char _pad_3c[18];
    unsigned char mEntry_type;     // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos2;           // +0x60
    unsigned int vertex_interpolate_spline_blur(EFC_VTX_HEAD * pVh);
    unsigned int vertex_interpolate_spline(EFC_VTX_HEAD * pVh);
    void vertex_move(unsigned int Flag);
};


#define SPR_DIFF ((float *)0x700003a0)

inline unsigned int vertex_interpolate_line(EFC_VTX_HEAD * pVh)
{
    if (pVh->mType == 1) {
        sceVu0CopyVector(pVh->pVtx[2], pVh->pVtx[1]);
        Vu0AddVector(SPR_DIFF, pVh->pVtx[1], pVh->pVtx[0]);
        sceVu0ScaleVector(pVh->pVtx[1], SPR_DIFF, 0.5f);
        pVh->pVtx[1][3] = 1.0f;
        return 2;
    }
    return pVh->mType;
}

void classEFFECT::vertex_move(unsigned int Flag)
{
    EFC_VTX_HEAD * pVh;
    int ctr;
    int div_num;

    pVh = mpData;
    if (pVh == 0) return;
    div_num = pVh->mNum;
    if (Flag & 2) pVh->mReset = 1;
    if (pVh->mReset) {
        pVh->mType = 0;
        pVh->mDraw = 0;
        ctr = 0;
        if (mEntry_type == 4) {
            for (; ctr <= div_num; ctr++) {
                Vu0CopyVectorMove(pVh->pVtx[ctr], mPos);
                Vu0CopyVectorMove(pVh->pVtx[ctr + div_num + 1], mPos2);
            }
        } else {
            for (; ctr <= div_num; ctr++) {
                Vu0CopyVectorMove(pVh->pVtx[ctr], mPos);
            }
        }
        pVh->mReset = 0;
        return;
    }
    if (!(Flag & 1)) return;
    if (pVh->mType < (unsigned char)div_num) pVh->mType++;
    ctr = div_num;
    if (mEntry_type == 4) {
        do {
            Vu0CopyVectorMove(pVh->pVtx[ctr], pVh->pVtx[ctr - 1]);
            Vu0CopyVectorMove(pVh->pVtx[ctr + div_num + 1], pVh->pVtx[ctr + div_num]);
        } while (--ctr != 0);
        Vu0CopyVectorMove(pVh->pVtx[0], mPos);
        Vu0CopyVectorMove(pVh->pVtx[div_num + 1], mPos2);
        if (pVh->mType < 3) pVh->mDraw = vertex_interpolate_spline_blur(pVh);
        else pVh->mDraw = pVh->mType;
    } else {
        do {
            Vu0CopyVectorMove(pVh->pVtx[ctr], pVh->pVtx[ctr - 1]);
        } while (--ctr != 0);
        Vu0CopyVectorMove(pVh->pVtx[0], mPos);
        if (pVh->mSpline) {
            if (pVh->mType < 3) pVh->mDraw = vertex_interpolate_spline(pVh);
            else pVh->mDraw = pVh->mType;
        } else {
            if (pVh->mType < 2) pVh->mDraw = vertex_interpolate_line(pVh);
            else pVh->mDraw = pVh->mType;
        }
    }
}

#endif
