// Recovered from c_efc03.cpp: calc_efc_set_path_ofs at 0x1771c0, 1296 bytes.

// Recovered from c_efc03.cpp: calc_efc_set_path_ofs at 0x1771c0, 1296 bytes.
// Works out a path generator's offset for its timer (1000 ticks a vertex).
// Linear paths (flag bit 0) blend the two vertices either side; others run a
// spline through the four vertices around the current one, wrapping on
// looping paths (bit 1) and clamping the ends otherwise. The result is scaled
// per axis by the packed scale bytes (0x10 means 1.0), then turned by the
// angles: a full YXZ matrix when the X angle is set, else a Y rotation.

#ifndef RECOVERED_CALC_EFC_SET_PATH_OFS_CPP
#define RECOVERED_CALC_EFC_SET_PATH_OFS_CPP

#include "include/vu0.h"

struct EFC_PATH_DATA {
    unsigned char mNum;             // +0x0
    unsigned char _pad_1[3];
    sceVu0FVECTOR *mpVtx;           // +0x4
};

struct EFC_SET_PATH_PARAM {
    unsigned char mType;            // +0x0
    unsigned char mFlag;            // +0x1
    unsigned short mTimer;          // +0x2
    unsigned int mScale;            // +0x4
    unsigned char _pad_8[4];
    EFC_PATH_DATA *pPath;           // +0xc
};

struct SPR_WORK {
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mSpl[4];          // 0x70000040
    sceVu0FVECTOR mVal;             // 0x70000080
    unsigned char _pad_90[0x170];
    sceVu0FMATRIX mMat;             // 0x70000200
};
#define SPR ((SPR_WORK *)0x70000000)

extern float DAT_004232f0[4096];

extern "C" void sceVu0ScaleVector(float *v0, float *v1, float t);
extern "C" void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
extern "C" void Set_spline_param_direct(sceVu0FMATRIX vParam, float *p0, float *p1, float *p2, float *p3);
extern "C" void Set_spline_param(sceVu0FMATRIX vParam, float *pVtx);
extern "C" void Get_spline_value(sceVu0FVECTOR pv, sceVu0FMATRIX vParam, float ratio);
void Vu0_make_matrix_YXZ(float (*m)[4], short *ang);

static inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }
static inline float COS(short a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }

#define SCALE_BYTE(s, sh) ((unsigned int)(((s) >> 24) & 0xff) * (((s) >> (sh)) & 0xff))

void calc_efc_set_path_ofs(EFC_SET_PATH_PARAM * pParam, short * pDir, float * Ofs)
{
    sceVu0FVECTOR * pVtx;
    float rate;
    int vnum;
    int vno;

    pVtx = pParam->pPath->mpVtx;
    vnum = pParam->pPath->mNum;
    rate = 0.001f * (float)(pParam->mTimer % 1000);
    vno = pParam->mTimer / 1000;

    if (pParam->mFlag & 1) {
        if (rate == 0.0f) {
            Vu0CopyVector(SPR->mVal, pVtx[vno]);
        } else {
            sceVu0ScaleVector(SPR->mSpl[0], pVtx[vno], 1.0f - rate);
            vno++;
            if (vno > vnum - 1) {
                vno = 0;
            }
            sceVu0ScaleVector(SPR->mSpl[1], pVtx[vno], rate);
            Vu0AddVector(SPR->mVal, SPR->mSpl[0], SPR->mSpl[1]);
        }
    } else {
        rate *= 0.33333334f;
        if (pParam->mFlag & 2) {
            if (vno == 0) {
                Set_spline_param_direct(SPR->mSpl, pVtx[vnum - 1], pVtx[0], pVtx[1], pVtx[2]);
            } else if (vno == vnum - 1) {
                Set_spline_param_direct(SPR->mSpl, pVtx[vnum - 2], pVtx[vnum - 1], pVtx[0], pVtx[1]);
            } else if (vno == vnum - 2) {
                Set_spline_param_direct(SPR->mSpl, pVtx[vnum - 3], pVtx[vnum - 2], pVtx[vnum - 1], pVtx[0]);
            } else {
                Set_spline_param(SPR->mSpl, pVtx[vno] - 4);
            }
            rate += 0.33333334f;
        } else {
            if (vno == 0) {
                Set_spline_param(SPR->mSpl, pVtx[0]);
            } else if (vno == vnum - 2) {
                Set_spline_param(SPR->mSpl, pVtx[vno] - 8);
                rate += 0.6666667f;
            } else {
                Set_spline_param(SPR->mSpl, pVtx[vno] - 4);
                rate += 0.33333334f;
            }
        }
        Get_spline_value(SPR->mVal, SPR->mSpl, rate);
    }

    if (pParam->mScale == 0x10101010) {
        Vu0CopyVector(Ofs, SPR->mVal);
    } else {
        Ofs[0] = SPR->mVal[0] * (0.00390625f * (float)SCALE_BYTE(pParam->mScale, 0));
        Ofs[1] = SPR->mVal[1] * (0.00390625f * (float)SCALE_BYTE(pParam->mScale, 8));
        Ofs[2] = SPR->mVal[2] * (0.00390625f * (float)SCALE_BYTE(pParam->mScale, 16));
    }
    Ofs[3] = 0.0f;

    if (pDir[0] != 0) {
        Vu0_make_matrix_YXZ(SPR->mMat, pDir);
        sceVu0ApplyMatrix(Ofs, SPR->mMat, Ofs);
    } else if (pDir[1] != 0) {
        float s = SIN(pDir[1]);
        float c = COS(pDir[1]);
        float x = Ofs[0];
        Ofs[0] = Ofs[2] * s + x * c;
        Ofs[1] = Ofs[1];
        Ofs[2] = Ofs[2] * c - x * s;
    }
}

#endif
