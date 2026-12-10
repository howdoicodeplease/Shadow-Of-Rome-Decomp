// Recovered from c_motion_diff.cpp: move at 0x23cb00, 876 bytes.

// Recovered from c_motion_diff.cpp: classMOTION_DIFF::move at 0x23cb00, 876 bytes.
// Steps a diff motion by one frame. At the start of a loop it points every
// joint's data cursor at its first key. For each joint in the motion
// (skipping joints past the model's count and fixed joints, and taking
// weapon joints from the second model) it reads the next key: a root move
// turned by the model's facing and added to oya_pos, a rotation rebuilt
// into the joint matrix at the model's base offset, or a position. Then it
// advances the frame, sets the result at the last frame, wraps past it, and
// fetches the next sequence word. Returns the result (1 at the end).
//
// The manifest names this function without C++ mangling, so it is written
// as a C function that calls the member body inline.

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

#include "include/vu0.h"

struct _JNT_WK {
    sceVu0FMATRIX mMat;             // +0x0
    unsigned char _pad_40[0x80];
    sceVu0FVECTOR mAng;             // +0xc0
    unsigned char _pad_d0[6];
    unsigned short mFlag;           // +0xd6
    unsigned char _pad_d8[8];
};

class classMODEL {
public:
    unsigned char _pad_0[0x62];
    short mAng_y;                   // +0x62
    unsigned char _pad_64[6];
    unsigned short mJnt_num;        // +0x6a
    unsigned char _pad_6c[8];
    sceVu0FVECTOR *mpBase_pos;      // +0x74
    unsigned char _pad_78[8];
    _JNT_WK *mpJnt;                 // +0x80
};

class classMOTION_DIFF {
public:
    unsigned char _pad_0[0x50];
    classMODEL *mpModel;            // +0x50
    classMODEL *mpModel2;           // +0x54
    unsigned char _pad_58[0x24];
    unsigned char *mpMotion_data;   // +0x7c
    unsigned char *mpJoint_kind;    // +0x80
    signed char *mpJoint_no;        // +0x84
    unsigned int *mpValue;          // +0x88
    unsigned int *mpSeq;            // +0x8c
    float mHokan_frame_max;         // +0x90
    float mHokan_frame;             // +0x94
    unsigned int mAttribute;        // +0x98
    unsigned int mSequence;         // +0x9c
    unsigned int mSequence_old;     // +0xa0
    unsigned int mSequence_mask;    // +0xa4
    unsigned int mResult;           // +0xa8
    unsigned int mFrame_no;         // +0xac
    unsigned short mFrame_no_max;   // +0xb0
    unsigned char mMotion_no;       // +0xb2
    unsigned char mMotion_no_old;   // +0xb3
    unsigned char mJoint_num;       // +0xb4
    unsigned char _pad_b5;
    unsigned char mJoint_ofs;       // +0xb6
    unsigned char _pad_b7[9];
    unsigned char *mpData[64];      // +0xc0
    float mValue[2];                // +0x1c0
    float mPos[3];                  // +0x1c8
    unsigned char mValue_flag;      // +0x1d4

    inline unsigned int move(float * oya_pos);
};

extern "C" void diff_value_get(classMOTION_DIFF *, float *, unsigned char **, unsigned char, float);
void Vu0_make_matrix_Y(float (*)[4], short);
void Vu0_make_matrix_XYZF(float (*)[4], float *);

inline unsigned int classMOTION_DIFF::move(float * oya_pos)
{
    classMODEL * pModel = mpModel;
    _JNT_WK * pJnt;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR move_value;
    signed char jnt_no;
    unsigned int i;
    unsigned char jnt_kind;
    unsigned char jnt_info;

    if (!(mAttribute & 8)) {
        return 0;
    }
    if (!mpMotion_data) {
        return 0;
    }
    if (mValue_flag & 1) {
        for (i = 0; i < mJoint_num; i++) {
            mpData[i] = mpMotion_data + mpValue[i];
        }
    }
    for (i = 0; i < mJoint_num; i++) {
        jnt_no = mpJoint_no[i];
        jnt_kind = mpJoint_kind[i];
        if (jnt_no > pModel->mJnt_num) {
            continue;
        }
        if ((unsigned char)jnt_kind & 8) {
            if (!mpModel2) {
                continue;
            }
            pJnt = &mpModel2->mpJnt[jnt_no];
            jnt_no = mJoint_ofs + jnt_no;
        } else {
            pJnt = &pModel->mpJnt[jnt_no];
        }
        if (pJnt->mFlag & 0x10) {
            continue;
        }
        jnt_info = jnt_kind;
        if (jnt_info & 1) {
            if (!(mAttribute & 0x40)) {
                continue;
            }
            diff_value_get(this, move_value, &mpData[i], mValue_flag | 8, mValue[1]);
            if (mValue_flag) {
                move_value[0] = 0.0f;
                move_value[1] = 0.0f;
                move_value[2] = 0.0f;
            }
            move_value[3] = 0.0f;
            Vu0_make_matrix_Y(mat, pModel->mAng_y);
            sceVu0ApplyMatrix(move_value, mat, move_value);
            sceVu0AddVector(oya_pos, oya_pos, move_value);
        } else if (jnt_info & 2) {
            diff_value_get(this, pJnt->mAng, &mpData[i], mValue_flag | 4, mValue[0]);
            Vu0_make_matrix_XYZF(pJnt->mMat, pJnt->mAng);
            pJnt->mMat[3][0] = pModel->mpBase_pos[jnt_no][0];
            pJnt->mMat[3][1] = pModel->mpBase_pos[jnt_no][1];
            pJnt->mMat[3][2] = pModel->mpBase_pos[jnt_no][2];
            pJnt->mMat[3][3] = 1.0f;
        } else if (jnt_info & 4) {
            diff_value_get(this, mPos, &mpData[i], mValue_flag | 2, mValue[1]);
            sceVu0CopyVector(pJnt->mMat[3], mPos);
            pJnt->mMat[3][3] = 1.0f;
        }
    }
    mFrame_no++;
    mValue_flag = 0;
    mResult = 0;
    if (mFrame_no == mFrame_no_max) {
        mResult = 1;
    }
    if (mFrame_no > mFrame_no_max) {
        mFrame_no = 0;
        mValue_flag = 1;
        mResult = 1;
    }
    mSequence_old = mSequence;
    mSequence = mpSeq[mFrame_no];
    return mResult;
}

extern "C" unsigned int move(classMOTION_DIFF *pDiff, float * oya_pos)
{
    return pDiff->move(oya_pos);
}

#endif
