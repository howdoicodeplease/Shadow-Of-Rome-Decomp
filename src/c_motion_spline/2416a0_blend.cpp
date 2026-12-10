// Recovered from c_motion_spline.cpp: blend at 0x2416a0, 1156 bytes.
// big10 clean C

#ifndef RECOVERED_BLEND_CPP
#define RECOVERED_BLEND_CPP

#include "include/vu0.h"

struct SPLINE_MOTION_WORK {
    unsigned char _pad_0[0x20];
    sceVu0FVECTOR sub;             // +0x20
    sceVu0FVECTOR sub_end;         // +0x30
    unsigned char _pad_40[0x2d0 - 0x40];
    unsigned int m2d0;             // +0x2d0
    unsigned char _pad_2d4[0x2dc - 0x2d4];
    unsigned int attr;             // +0x2dc
    unsigned int seq;              // +0x2e0
    unsigned char _pad_2e4;
    unsigned char m2e5;            // +0x2e5
    unsigned char _pad_2e6[0x2f0 - 0x2e6];
    unsigned int frame;            // +0x2f0
    unsigned int frame_max;        // +0x2f4
    unsigned char _pad_2f8[0x304 - 0x2f8];
    float frame_rate;              // +0x304
    float rate;                    // +0x308
    unsigned int m30c;             // +0x30c
    unsigned int m310;             // +0x310
    unsigned char _pad_314[0x330 - 0x314];
};

struct SLOPE_ADJ_WORK {
    unsigned char _pad_0[8];
    float scale_x;                 // +0x08
    float scale_z;                 // +0x0c
    unsigned char _pad_10[0xc];
    float ofs_y;                   // +0x1c
};

struct MODEL_PARTS {
    unsigned char _pad_0[0xd6];
    unsigned short mFlag;          // +0xd6
    unsigned char _pad_d8[0xe0 - 0xd8];
};

class classMODEL {
public:
    unsigned char _pad_0[0x10];
    sceVu0FMATRIX mMatrix;         // +0x10
    unsigned char _pad_50[0x6a - 0x50];
    unsigned short mParts_num;     // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    MODEL_PARTS * mpParts;         // +0x80
};

struct MOT_BLEND_TBL {
    sceVu0FMATRIX * m0;
    sceVu0FMATRIX * m4;
    sceVu0FMATRIX * m8;
};
extern MOT_BLEND_TBL DAT_00458e00[2];
extern MOT_BLEND_TBL DAT_00458e04[2];
extern MOT_BLEND_TBL DAT_00458e08[2];
extern sceVu0FMATRIX * DAT_004b0d70[2] __attribute__((section(".sdata")));

class classMOTION_BASE {
public:
    void hokan_matrix(void * pM0, void * pM1, void * pM2, float rate, unsigned int main_axis_no, unsigned int calc_axis_no);
};

class classMOTION_SPLINE : public classMOTION_BASE {
public:
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR mWorld_sub;      // +0x10
    unsigned char _pad_20[0x34 - 0x20];
    unsigned int mAttr;            // +0x34
    unsigned char _pad_38[0x50 - 0x38];
    classMODEL * mpModel;          // +0x50
    unsigned char _pad_54[4];
    SLOPE_ADJ_WORK * mpSlp;        // +0x58
    unsigned char _pad_5c[0x8c - 0x5c];
    unsigned int m8c;              // +0x8c
    float m90;                     // +0x90
    float m94;                     // +0x94
    unsigned int m98;              // +0x98
    unsigned int m9c;              // +0x9c
    unsigned int ma0;              // +0xa0
    unsigned char _pad_a4[4];
    unsigned int ma8;              // +0xa8
    unsigned int mac;              // +0xac
    short mb0;                     // +0xb0
    unsigned char mb2;             // +0xb2
    unsigned char mb3;             // +0xb3
    unsigned char _pad_b4[0xc0 - 0xb4];
    sceVu0FMATRIX mMat[4];         // +0xc0
    unsigned char _pad_1c0[0x1d0 - 0x1c0];
    SPLINE_MOTION_WORK * mpSpline_motion_work; // +0x1d0
    unsigned char _pad_1d4[0x1f4 - 0x1d4];
    unsigned char mRegist_num;     // +0x1f4
    unsigned char _pad_1f5;
    unsigned char mMat_no;         // +0x1f6
    unsigned char _pad_1f7;
    signed char mMotion_work_no_tbl[4]; // +0x1f8
    void blend(void);
    SPLINE_MOTION_WORK * work_get(unsigned int type)
    {
        signed char idx = mMotion_work_no_tbl[type];
        SPLINE_MOTION_WORK * p;
        if (idx < 0) {
            p = 0;
        } else {
            p = &mpSpline_motion_work[idx];
        }
        return p;
    }
    void blend_sub(classMODEL * pModel, SPLINE_MOTION_WORK * pSmw)
    {
        if (pSmw) {
            sceVu0FMATRIX * pM2;
            sceVu0FMATRIX * pM1;
            sceVu0FMATRIX * pM0;
            unsigned int i;
            unsigned int attr;
            float rate;
            attr = pSmw->attr;
            if (attr & 8) {
                i = 0;
                rate = pSmw->rate / pSmw->frame_rate;
                pM0 = DAT_00458e00[(attr & 2) >> 1].m0;
                pM1 = DAT_00458e04[(attr & 2) >> 1].m0;
                pM2 = DAT_00458e08[(attr & 2) >> 1].m0;
                for (; i < pModel->mParts_num; i++) {
                    MODEL_PARTS * pParts = &pModel->mpParts[i];
                    unsigned short flag = pParts->mFlag;
                    if (flag & 0x20) continue;
                    if (flag & 1) continue;
                    if (attr & 5) {
                        if (attr & 4) {
                            if (!(flag & 4)) continue;
                        } else {
                            if (!(flag & 2)) continue;
                        }
                    }
                    hokan_matrix(pM2[i], pM0[i], pM1[i], rate, 0, 1);
                }
            }
        }
    }
};

void classMOTION_SPLINE::blend(void)
{
    unsigned int type;
    SPLINE_MOTION_WORK * pSmw;
    classMODEL * pModel;
    if (mRegist_num < 2) {
        return;
    }
    pModel = mpModel;
    sceVu0CopyMatrix(DAT_004b0d70[0][mMat_no], mMat[1]);
    sceVu0CopyMatrix(DAT_004b0d70[1][mMat_no], mMat[3]);
    type = 3;
    pSmw = work_get(type);
    blend_sub(pModel, pSmw);
    sceVu0CopyMatrix(mMat[1], DAT_004b0d70[0][mMat_no]);
    sceVu0CopyMatrix(DAT_004b0d70[0][mMat_no], mMat[0]);
    sceVu0CopyMatrix(DAT_004b0d70[1][mMat_no], mMat[2]);
    type = 2;
    pSmw = work_get(type);
    blend_sub(pModel, pSmw);
    sceVu0CopyMatrix(mMat[0], DAT_004b0d70[0][mMat_no]);
}

#endif
