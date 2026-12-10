// Recovered from c_motion_spline.cpp: ik_world_calc_sub at 0x23fce0, 928 bytes.
// Fable C with vu0.h helpers

#ifndef RECOVERED_IK_WORLD_CALC_SUB_CPP
#define RECOVERED_IK_WORLD_CALC_SUB_CPP

#include "include/vu0.h"

struct IK_INFO {
    sceVu0FVECTOR mOfs;            // +0x00
    unsigned char _pad_10[0x30 - 0x10];
    sceVu0FVECTOR mEnd_ofs;        // +0x30
    unsigned char _pad_40[0x5c - 0x40];
    float mScale;                  // +0x5c
    unsigned int mAttr;            // +0x60
    unsigned char _pad_64[0x6a - 0x64];
    unsigned char mTop_jnt;        // +0x6a
    unsigned char mJnt;            // +0x6b
    unsigned char _pad_6c[2];
    unsigned char mEnd_jnt;        // +0x6e
    unsigned char _pad_6f;
};

struct IK_POS_WORK {
    sceVu0FMATRIX mMat;            // +0x00
    sceVu0FMATRIX mWmat;           // +0x40
    sceVu0FVECTOR mPos;            // +0x80
    sceVu0FVECTOR mPos2;           // +0x90
};

struct IK_WORK {
    sceVu0FVECTOR mVec;            // +0x00
    sceVu0FVECTOR mTrans;          // +0x10
    sceVu0FVECTOR mRot;            // +0x20
    sceVu0FVECTOR mRot2;           // +0x30
    IK_POS_WORK mPos_work;         // +0x40
};

struct SCALE_WK {
    unsigned char _pad_0[8];
    float mX;                      // +0x08
    float mZ;                      // +0x0c
};

class classMODEL {
public:
    unsigned char _pad_0[0x10];
    sceVu0FMATRIX mMat;            // +0x10
    unsigned char _pad_50[0x6c - 0x50];
    unsigned char * mpParent;      // +0x6c
};

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[80];
    classMODEL * mpModel;          // +0x50
    unsigned char _pad_54[4];
    SCALE_WK * mpScale;            // +0x58
    void ik_world_calc_sub(IK_INFO * pInfo, IK_WORK * pWork, float (*pLmat_top)[4][4]);
};

extern "C" void Vu0_make_matrix_XYZF(void *, float *);

void classMOTION_SPLINE::ik_world_calc_sub(IK_INFO * pInfo, IK_WORK * pWork, float (*pLmat_top)[4][4])
{
    sceVu0FMATRIX null_mat;
    sceVu0FMATRIX wmat_end_p1;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR fv;
    IK_POS_WORK * pPos_work = &pWork->mPos_work;
    classMODEL * pModel = mpModel;
    unsigned int jnt_no;
    float (*pLmat)[4];
    unsigned int parent_no;

    sceVu0CopyMatrix(null_mat, pModel->mMat);
    jnt_no = pInfo->mJnt;
    pLmat = pLmat_top[jnt_no];
    sceVu0CopyMatrix(mat, pLmat);
    while (jnt_no) {
        parent_no = pModel->mpParent[jnt_no];
        jnt_no = parent_no;
        pLmat = pLmat_top[jnt_no];
        sceVu0MulMatrix(mat, pLmat, mat);
    }
    sceVu0MulMatrix(pPos_work->mWmat, null_mat, mat);
    sceVu0ApplyMatrix(pPos_work->mPos, pPos_work->mWmat, pInfo->mOfs);
    if (pInfo->mAttr & 4) {
        sceVu0ScaleVector(pWork->mVec, pWork->mVec, pInfo->mScale);
        sceVu0ApplyMatrix(fv, pPos_work->mWmat, pWork->mVec);
        sceVu0AddVector(pPos_work->mPos2, pPos_work->mPos, fv);
        if (!(pInfo->mAttr & 0x20) && mpScale) {
            pWork->mTrans[0] *= mpScale->mX;
            pWork->mTrans[2] *= mpScale->mZ;
        }
        sceVu0ApplyMatrix(fv, null_mat, pWork->mTrans);
        if (pInfo->mAttr & 0x400) {
            Vu0_make_matrix_XYZF(mat, pWork->mRot2);
            sceVu0MulMatrix(wmat_end_p1, null_mat, mat);
            sceVu0CopyVector(wmat_end_p1[3], fv);
            Vu0_make_matrix_XYZF(mat, pWork->mRot);
            sceVu0MulMatrix(mat, wmat_end_p1, mat);
            sceVu0ApplyMatrix(fv, mat, pInfo->mEnd_ofs);
            sceVu0CopyVector(mat[3], fv);
            sceVu0CopyMatrix(pPos_work->mMat, mat);
            sceVu0InversMatrix(mat, mat);
            sceVu0MulMatrix(pLmat_top[pInfo->mEnd_jnt], mat, wmat_end_p1);
            pWork->mTrans[1] += pPos_work->mMat[3][1] - wmat_end_p1[3][1];
        } else {
            if (!(pInfo->mAttr & 0x800)) {
                sceVu0UnitMatrix(pLmat_top[pInfo->mTop_jnt]);
            } else {
                Vu0_make_matrix_XYZF(mat, pWork->mRot);
                sceVu0MulMatrix(pPos_work->mMat, null_mat, mat);
            }
            sceVu0CopyVector(pPos_work->mMat[3], fv);
        }
    } else {
        sceVu0InversMatrix(mat, pLmat_top[pInfo->mJnt]);
        sceVu0MulMatrix(mat, pPos_work->mWmat, mat);
        sceVu0ScaleVector(pWork->mVec, pWork->mVec, pInfo->mScale);
        sceVu0ApplyMatrix(fv, mat, pWork->mVec);
        sceVu0AddVector(pPos_work->mPos2, pPos_work->mPos, fv);
        sceVu0ApplyMatrix(fv, null_mat, pWork->mTrans);
        fv[3] = 1.0f;
        Vu0_make_matrix_XYZF(mat, pWork->mRot);
        sceVu0MulMatrix(mat, null_mat, mat);
        sceVu0CopyVector(mat[3], fv);
        sceVu0CopyMatrix(pPos_work->mMat, mat);
    }
}

#endif
