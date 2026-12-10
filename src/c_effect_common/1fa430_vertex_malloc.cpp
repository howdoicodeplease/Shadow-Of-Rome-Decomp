// Recovered from c_effect_common.cpp: vertex_malloc at 0x1fa430, 576 bytes.

#ifndef RECOVERED_VERTEX_MALLOC_CPP
#define RECOVERED_VERTEX_MALLOC_CPP

// Recovered from c_effect_common.cpp: classEFFECT::vertex_malloc at 0x1fa430, 576 bytes.
// Allocates the vertex list for a line or polygon effect. Data packs the
// entry type (low byte), division count, end alpha and vertex type. Types 4,
// 5, 20 and 21 are drawn as splines; types 3, 16, 18 and 19 are not; any other
// type fails. Type 4 keeps two rows of points (both seeded from the current
// and the previous position); the rest keep one row seeded from the current
// position. Returns 1 on success, 0 when the type is unknown or the heap is
// full.

#include "include/vu0.h"

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

struct EFC_VTX_HEAD {
    unsigned char mDiv_num;        // +0x0
    unsigned char mA_end;          // +0x1
    unsigned char mVtx_type;       // +0x2
    unsigned char mNum;            // +0x3
    sceVu0FVECTOR * pVtx;          // +0x4
    unsigned char mFlag;           // +0x8
    unsigned char mSpline_flag;    // +0x9
    unsigned char mCnt;            // +0xa
    unsigned char _pad_b[5];
};

class classEFFECT {
public:
    unsigned char _pad_0[0x38];
    EFC_VTX_HEAD * mpData;          // +0x38
    unsigned char _pad_3c[0x12];
    unsigned char mEntry_type;      // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    unsigned int vertex_malloc(unsigned int Data);
};

extern classHEAP DAT_004bd6c0;

unsigned int classEFFECT::vertex_malloc(unsigned int Data)
{
    EFC_VTX_HEAD * pVh;
    unsigned int entry_type;
    unsigned int div_num;
    unsigned int a_end;
    unsigned int vtx_type;
    unsigned int ctr;
    unsigned int spline_flag;

    entry_type = Data & 0xff;
    switch (entry_type) {
    case 3:
    case 16:
    case 18:
    case 19:
        spline_flag = 0;
        break;
    case 4:
    case 5:
    case 20:
    case 21:
        spline_flag = 1;
        break;
    default:
        return 0;
    }
    div_num = (Data >> 8) & 0xff;
    a_end = (Data >> 16) & 0xff;
    vtx_type = (Data >> 24) & 0xff;
    if (entry_type == 4) {
        pVh = (EFC_VTX_HEAD *)DAT_004bd6c0.malloc((div_num + 1) * 32 + sizeof(EFC_VTX_HEAD), 16);
        if (pVh == 0) {
            return 0;
        }
        pVh->pVtx = (sceVu0FVECTOR *)(pVh + 1);
        for (ctr = 0; ctr <= div_num; ctr++) {
            Vu0CopyVectorMove(pVh->pVtx[ctr], mPos);
            Vu0CopyVectorMove(pVh->pVtx[ctr + div_num + 1], mPos_old);
        }
    } else {
        pVh = (EFC_VTX_HEAD *)DAT_004bd6c0.malloc((div_num + 1) * 16 + sizeof(EFC_VTX_HEAD), 16);
        if (pVh == 0) {
            return 0;
        }
        pVh->pVtx = (sceVu0FVECTOR *)(pVh + 1);
        for (ctr = 0; ctr <= div_num; ctr++) {
            Vu0CopyVectorMove(pVh->pVtx[ctr], mPos);
        }
    }
    mEntry_type = entry_type;
    mpData = pVh;
    pVh->mDiv_num = div_num;
    pVh->mA_end = a_end;
    pVh->mVtx_type = vtx_type;
    if ((unsigned char)vtx_type == 0) {
        pVh->mNum = 0;
        pVh->mCnt = 0;
        pVh->mFlag = 1;
    } else {
        pVh->mCnt = pVh->mNum = pVh->mDiv_num;
        pVh->mFlag = 0;
    }
    pVh->mSpline_flag = spline_flag;
    return 1;
}

#endif
