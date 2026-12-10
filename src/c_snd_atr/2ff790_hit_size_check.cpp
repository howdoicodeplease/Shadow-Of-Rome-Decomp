// Recovered from c_snd_atr.cpp: hit_size_check at 0x2ff790, 776 bytes.
// big10 clean C

#ifndef RECOVERED_HIT_SIZE_CHECK_CPP
#define RECOVERED_HIT_SIZE_CHECK_CPP

// classSND_ATR::hit_size_check  0x2ff790  (776 bytes)
// from c_snd_atr.cpp.  Returns how much of a square field round a position
// lies inside a sound attribute box (rotated about Y round its centre), as
// the overlap area, or 0 when no corner of the field is inside.

#include "include/vu0.h"

struct SNDATR_PARAM {
    float mMin[3];                  // +0x00
    float mMax[3];                  // +0x0c
    unsigned char mId;              // +0x18
    unsigned char mAttr;            // +0x19
    unsigned short mRot;            // +0x1a
    unsigned char _pad_1c[4];
};

class classSND_ATR {
public:
    void *mpHead;                   // +0x0
    int hit_size_check(SNDATR_PARAM *pSp, float *pos, float field_size);
};

void Vu0_make_matrix_Y(float (*)[4], short);

#define MAXF(a, b) ((a) > (b) ? (a) : (b))
#define MINF(a, b) ((a) < (b) ? (a) : (b))
#define IN_BOX(p, x, z) ((p)->mMin[0] <= (x) && !((p)->mMax[0] < (x)) && (p)->mMin[2] <= (z) && !((p)->mMax[2] < (z)))

int classSND_ATR::hit_size_check(SNDATR_PARAM *pSp, float *pos, float field_size)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR pos_tmp;
    float s0x;
    float s0z;
    float s1x;
    float s1z;
    float size;
    float cx;
    float cy;
    float cz;

    if (pSp->mAttr & 1) {
        if (!(pSp->mMin[1] <= pos[1]) || pSp->mMax[1] < pos[1])
            return 0;
    }
    cx = pSp->mMin[0] + (pSp->mMax[0] - pSp->mMin[0]) / 2.0f;
    cy = pSp->mMin[1] + (pSp->mMax[1] - pSp->mMin[1]) / 2.0f;
    cz = pSp->mMin[2] + (pSp->mMax[2] - pSp->mMin[2]) / 2.0f;
    pos_tmp[0] = pos[0] - cx;
    pos_tmp[1] = pos[1] - cy;
    pos_tmp[2] = pos[2] - cz;
    pos_tmp[3] = 1.0f;
    Vu0_make_matrix_Y(mat, -pSp->mRot);
    sceVu0ApplyMatrix(pos_tmp, mat, pos_tmp);
    pos_tmp[0] += cx;
    pos_tmp[1] += cy;
    pos_tmp[2] += cz;
    s0x = pos_tmp[0] - field_size;
    s1x = pos_tmp[0] + field_size;
    s0z = pos_tmp[2] - field_size;
    s1z = pos_tmp[2] + field_size;
    if (IN_BOX(pSp, s0x, s0z) || IN_BOX(pSp, s1x, s0z) || IN_BOX(pSp, s0x, s1z) || IN_BOX(pSp, s1x, s1z)) {
        s0x = MAXF(s0x, pSp->mMin[0]);
        s1x = MINF(s1x, pSp->mMax[0]);
        s0z = MAXF(s0z, pSp->mMin[2]);
        s1z = MINF(s1z, pSp->mMax[2]);
        size = (s1x - s0x) * (s1z - s0z);
        size = size < 0.0f ? -size : size;
    } else {
        size = 0.0f;
    }
    return (int)size;
}

#endif
