// Recovered from c_motion_diff.cpp: set at 0x23ce70, 504 bytes.

#ifndef RECOVERED_SET_CPP
#define RECOVERED_SET_CPP

// Recovered from c_motion_diff.cpp: classMOTION_DIFF::set at 0x23ce70, 504 bytes.
// Starts motion number (data & 0xff) from the LCP bank at frame 0: records the
// joint kind and number tables, the per-frame offset and sequence tables, the
// first two values after the offset table and the first sequence word. With a
// blend length ((data >> 8) & 0xff, cleared by common attribute bit 0) it saves
// every joint's current matrix as the blend source.

#include "include/vu0.h"

struct _JNT_WK {
    sceVu0FMATRIX mMat;             // +0x0
    unsigned char _pad_40[0x40];
    sceVu0FMATRIX mHokan_mat;       // +0x80
    unsigned char _pad_c0[0x20];
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;        // +0x6a
    unsigned char _pad_6c[0x14];
    _JNT_WK *mpJnt;                 // +0x80
};

class classMOTION_DIFF {
public:
    unsigned char _pad_0[0x34];
    unsigned int mCommon_attr;      // +0x34
    void *mpLcp;                    // +0x38
    unsigned char _pad_3c[0x14];
    classMODEL *mpModel;            // +0x50
    unsigned char _pad_54[0x28];
    unsigned char *mpMotion_data;   // +0x7c
    unsigned char *mpJoint_kind;    // +0x80
    unsigned char *mpJoint_no;      // +0x84
    float *mpValue;                 // +0x88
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
    unsigned char _pad_b5[0x1c0 - 0xb5];
    float mValue[2];                // +0x1c0
    unsigned char _pad_1c8[0x1d4 - 0x1c8];
    unsigned char mValue_flag;      // +0x1d4

    unsigned int set(unsigned int data, unsigned int attr);
};

unsigned int classMOTION_DIFF::set(unsigned int data, unsigned int attr)
{
    classMODEL *pModel;
    _JNT_WK *pJnt;
    unsigned int mot_ofs;
    unsigned char *pMot;
    float *pValue;
    unsigned int i;
    unsigned char mot_no;
    unsigned char hokan_frame;
    unsigned int *pLcp;

    pLcp = (unsigned int *)mpLcp;
    mot_no = data;
    hokan_frame = data >> 8;
    pModel = mpModel;
    mot_ofs = pLcp[mot_no + 1];
    if (mot_ofs == 0) {
        mpMotion_data = 0;
        return 0;
    }
    pMot = (unsigned char *)pLcp + mot_ofs;
    if (pMot == 0) {
        mpMotion_data = 0;
        return 0;
    }
    mpMotion_data = pMot;
    mFrame_no_max = *(unsigned short *)pMot - 1;
    mFrame_no = 0;
    mJoint_num = pMot[2];
    mpJoint_kind = pMot + 3;
    mpJoint_no = mpJoint_kind + mJoint_num;
    mpSeq = (unsigned int *)(((unsigned int)mpJoint_no + mJoint_num + 3) & ~3);
    mpValue = (float *)(mpSeq + 1);
    mpSeq = (unsigned int *)(pMot + *mpSeq);
    pValue = mpValue + mJoint_num;
    mValue[0] = *pValue;
    pValue++;
    mValue[1] = *pValue;
    mValue_flag = 1;
    mMotion_no_old = mMotion_no;
    mMotion_no = mot_no;
    mAttribute = attr | 8;
    mSequence = mpSeq[mFrame_no];
    mSequence_old = 0;
    if (mCommon_attr & 1) {
        hokan_frame = 0;
        mCommon_attr &= ~1;
    }
    if (hokan_frame) {
        mHokan_frame_max = hokan_frame;
        mHokan_frame = (float)(hokan_frame - 1);
        for (i = 0; i < pModel->mJnt_num; i++) {
            pJnt = &pModel->mpJnt[i];
            Vu0CopyMatrixDstRW(pJnt->mHokan_mat, pJnt->mMat);
        }
    } else {
        mHokan_frame_max = 0.0f;
        mHokan_frame = 0.0f;
    }
    return 1;
}

#endif
