// Recovered from c_efc05.cpp: efc0510_blood_mouth3 at 0x1960c0, 380 bytes.

// Recovered from c_efc05.cpp: classEFC05::efc0510_blood_mouth3 at 0x1960c0, 380 bytes.
// Blood trail from the mouth: allocates the vertex trail once, kills itself
// when its timer runs out, and each frame shifts the trail one vertex back,
// pulling each vertex toward the mouth joint, before the head vertex snaps
// to the effect position.

#ifndef RECOVERED_EFC0510_BLOOD_MOUTH3_CPP
#define RECOVERED_EFC0510_BLOOD_MOUTH3_CPP

#include "include/vu0.h"

struct EFC_VTX_HEAD {
    unsigned char mNum;             // +0x0
    unsigned char _pad_1[3];
    sceVu0FVECTOR *pVtx;            // +0x4
};

class classEFFECT {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x1a];
    unsigned char mRno0;            // +0x2c
    unsigned char _pad_2d[0xb];
    unsigned int *mpData;           // +0x38
    unsigned char _pad_3c[0x14];
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x38];
    float (*mpMat)[4];              // +0x98
    int mTimer;                     // +0x9c

    unsigned int vertex_malloc(unsigned int Data);
    void vertex_move(unsigned int Flag);
};

class classEFC05 : public classEFFECT {
public:
    void efc0510_blood_mouth3(void);
};

void classEFC05::efc0510_blood_mouth3(void)
{
    float (*pMat)[4];
    EFC_VTX_HEAD *pVh;
    int div_num;
    int cnt;
    sceVu0FVECTOR temp_vec;
    sceVu0FVECTOR temp_vec2;
    float f_cnt;
    float f_num;

    pMat = mpMat;
    switch (mRno0) {
    case 0:
        if (vertex_malloc(0x17f0803) == 0) {
            mStatus |= 0x8000;
            return;
        }
        mTimer = 0;
        mRno0 = 1;
    case 1:
        if ((unsigned int)--mTimer < 2) {
            mStatus |= 0x8000;
        }
        break;
    }
    if (mRno0 != 0) {
        pVh = (EFC_VTX_HEAD *)mpData;
        if (pVh != 0) {
            div_num = pVh->mNum;
            f_num = (float)div_num;
            sceVu0SubVector(temp_vec, pMat[3], pVh->pVtx[div_num]);
            for (; div_num > 0; div_num--) {
                cnt = div_num - 1;
                f_cnt = (float)div_num;
                sceVu0CopyVector(pVh->pVtx[div_num], pVh->pVtx[cnt]);
                sceVu0ScaleVector(temp_vec2, temp_vec, f_cnt / (2.0f * f_num));
                sceVu0AddVector(pVh->pVtx[div_num], pVh->pVtx[div_num], temp_vec2);
            }
            sceVu0CopyVector(pVh->pVtx[0], mPos);
        }
    }
    vertex_move(1);
}

#endif
