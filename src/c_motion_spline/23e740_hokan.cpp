// Recovered from c_motion_spline.cpp: hokan at 0x23e740, 1196 bytes.
// classMOTION_SPLINE::hokan; !float for c.eq operand order, Vu0CopyMatrixMove, (p + j)[ofs]

#ifndef RECOVERED_HOKAN_CPP
#define RECOVERED_HOKAN_CPP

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
    sceVu0FMATRIX mMat;            // +0x00
    unsigned char _pad_40[0x80 - 0x40];
    sceVu0FMATRIX mLmat;           // +0x80
    unsigned char _pad_c0[0xd6 - 0xc0];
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

extern sceVu0FMATRIX DAT_005201e0[];
extern sceVu0FMATRIX DAT_005211e0[];

typedef void (*HOKAN_FUNC)(sceVu0FMATRIX *, void *, float);

extern "C" void sceVu0MulMatrix(sceVu0FMATRIX, sceVu0FMATRIX, sceVu0FMATRIX);
extern "C" void sceVu0InversMatrix(sceVu0FMATRIX, sceVu0FMATRIX);

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[0x50];
    classMODEL * mpModel;          // +0x50
    classMODEL * mpModel2;         // +0x54
    unsigned char _pad_58[0x68 - 0x58];
    HOKAN_FUNC mpHokan_func;       // +0x68
    unsigned char _pad_6c[0x74 - 0x6c];
    void * mpHokan_arg;            // +0x74
    unsigned char _pad_78[0xb6 - 0x78];
    unsigned char mJnt_ofs;        // +0xb6
    unsigned char _pad_b7[0xc0 - 0xb7];
    sceVu0FMATRIX mMat[4];         // +0xc0
    unsigned char _pad_1c0[0x1d0 - 0x1c0];
    SPLINE_MOTION_WORK * mpSpline_motion_work; // +0x1d0
    unsigned char _pad_1d4[0x1f4 - 0x1d4];
    unsigned char mRegist_num;     // +0x1f4
    unsigned char _pad_1f5;
    unsigned char mMat_no;         // +0x1f6
    signed char mJnt_no;           // +0x1f7
    signed char mMotion_work_no_tbl[4]; // +0x1f8
    void hokan(void);
    void hokan_sub(classMODEL * pModel, SPLINE_MOTION_WORK * pSmw, float rate);
    SPLINE_MOTION_WORK * work_get(unsigned int type)
    {
        int idx = mMotion_work_no_tbl[type];
        SPLINE_MOTION_WORK * p;
        if (idx < 0) {
            p = 0;
        } else {
            p = &mpSpline_motion_work[idx];
        }
        return p;
    }
};

void classMOTION_SPLINE::hokan(void)
{
    SPLINE_MOTION_WORK * pSmw_tbl[2];
    SPLINE_MOTION_WORK * pSmw;
    MODEL_PARTS * pJnt;
    classMODEL * pModel;
    sceVu0FMATRIX * pHokan_mat;
    sceVu0FMATRIX * pLmat;
    unsigned int hokan_copy_flg;
    int i;
    int jnt_no;
    float rate;
    sceVu0FMATRIX mat;
    sceVu0FMATRIX inv_mat;
    unsigned int type;

    pModel = mpModel;
    pHokan_mat = DAT_005201e0;
    pLmat = DAT_005211e0;
    hokan_copy_flg = 0;
    type = 1;
    pSmw_tbl[0] = work_get(type);
    type = 0;
    pSmw_tbl[1] = work_get(type);
    pSmw = pSmw_tbl[0];
    if (pSmw && (pSmw->attr & 1)) {
        jnt_no = mJnt_no;
        if (jnt_no > 0) {
            sceVu0MulMatrix(mat, mMat[1], pLmat[jnt_no]);
            sceVu0InversMatrix(inv_mat, mMat[0]);
            sceVu0MulMatrix(mat, inv_mat, mat);
            sceVu0CopyVector(pLmat[mJnt_no][0], mat[0]);
            sceVu0CopyVector(pLmat[mJnt_no][1], mat[1]);
            sceVu0CopyVector(pLmat[mJnt_no][2], mat[2]);
        }
    }
    for (i = 0; i < 2; i++) {
        pSmw = pSmw_tbl[i];
        if (!pSmw) continue;
        if (!(pSmw->attr & 8)) continue;
        if (!pSmw->rate) continue;
        if (!hokan_copy_flg) {
            hokan_copy_flg = 1;
            for (jnt_no = 0; jnt_no < pModel->mParts_num; jnt_no++) {
                pJnt = &pModel->mpParts[jnt_no];
                Vu0CopyMatrixMove(pHokan_mat[jnt_no], pJnt->mLmat);
            }
            if (mpModel2) {
                for (jnt_no = 0; jnt_no < mpModel2->mParts_num; jnt_no++) {
                    pJnt = &mpModel2->mpParts[jnt_no];
                    Vu0CopyMatrixMove((pHokan_mat + jnt_no)[mJnt_ofs], pJnt->mLmat);
                }
            }
            Vu0CopyMatrixMove(pLmat[mMat_no], mMat[pSmw->attr & 1]);
        }
        rate = pSmw->rate / pSmw->frame_rate;
        hokan_sub(pModel, pSmw, rate);
        if (mpHokan_func) {
            mpHokan_func(pLmat, mpHokan_arg, rate);
        }
    }
    for (jnt_no = 0; jnt_no < pModel->mParts_num; jnt_no++) {
        pJnt = &pModel->mpParts[jnt_no];
        if (pJnt->mFlag & 8) {
            pJnt->mFlag &= 0xfff7;
            Vu0CopyMatrixMove(pJnt->mMat, pLmat[jnt_no]);
        }
    }
    if (mpModel2) {
        for (jnt_no = 0; jnt_no < mpModel2->mParts_num; jnt_no++) {
            pJnt = &mpModel2->mpParts[jnt_no];
            if (pJnt->mFlag & 8) {
                pJnt->mFlag &= 0xfff7;
                Vu0CopyMatrixMove(pJnt->mMat, (pLmat + jnt_no)[mJnt_ofs]);
            }
        }
    }
}

#endif
