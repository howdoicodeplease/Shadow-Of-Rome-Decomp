// Recovered from c_motion_event.cpp: move at 0x23d340, 728 bytes.
// motion event frame step

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// Recovered from c_motion_event.cpp: classMOTION_EVENT::move at 0x23d340,
// 728 bytes. Plays one frame of a motion event on the model's joints: for
// each animated joint (on this model, or with bit 8 on the second model at
// a joint offset) it applies the frame's change to the parent position
// (bit 1), to the joint rotation, rebuilding its matrix and restoring its
// initial offset (bit 2), or to the joint offset (bit 4). Returns 1 once the
// event has run past its last frame.

#ifndef RECOVERED_C_MOTION_EVENT_MOVE_CPP
#define RECOVERED_C_MOTION_EVENT_MOVE_CPP

#include "include/vu0.h"

struct _JNT_WK {
    sceVu0FMATRIX mat;              // +0x00 (row 3 is the offset)
    unsigned char _pad_40[0xc0 - 0x40];
    sceVu0FVECTOR rot;              // +0xc0
    unsigned char _pad_d0[0xe0 - 0xd0];
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;        // +0x6a
    unsigned char _pad_6c[0x74 - 0x6c];
    sceVu0FVECTOR *mpJnt_ofs;       // +0x74
    unsigned char _pad_78[0x80 - 0x78];
    _JNT_WK *mpJnt;                 // +0x80
};

extern void Vu0_make_matrix_XYZF(sceVu0FMATRIX m, float *rot);

class classMOTION_EVENT {
public:
    unsigned char _pad_0[0x50];
    classMODEL *mpModel;            // +0x50
    classMODEL *mpModel2;           // +0x54
    unsigned char _pad_58[0x7c - 0x58];
    void *mpData;                   // +0x7c
    unsigned char *mpJnt_info;      // +0x80
    signed char *mpJnt_no;          // +0x84
    unsigned char _pad_88[0x8c - 0x88];
    unsigned int *mpFrame_tbl;      // +0x8c
    unsigned char _pad_90[0x98 - 0x90];
    unsigned int mFlag;             // +0x98
    unsigned int mFrame_value;      // +0x9c
    unsigned int mFrame_value_old;  // +0xa0
    unsigned char _pad_a4[0xa8 - 0xa4];
    unsigned int mEnd_flag;         // +0xa8
    unsigned int mFrame;            // +0xac
    unsigned short mFrame_max;      // +0xb0
    unsigned char _pad_b2[0xb4 - 0xb2];
    unsigned char mJnt_cnt;         // +0xb4
    unsigned char _pad_b5[1];
    unsigned char mJnt_ofs;         // +0xb6
    unsigned char _pad_b7[0xc0 - 0xb7];
    unsigned int mWork[64];         // +0xc0
    float mRot_rate_rev;            // +0x1c0
    float mPos_rate_rev;            // +0x1c4
    unsigned char _pad_1c8[0x1d4 - 0x1c8];
    unsigned char mInit_need_flag;  // +0x1d4
    unsigned int move(float *oya_pos);
    void diff_value_get(float *val, unsigned int *pWork, unsigned char flag, float rate);
};

unsigned int classMOTION_EVENT::move(float *oya_pos)
{
    classMODEL *pModel = mpModel;
    _JNT_WK *pJnt;
    sceVu0FVECTOR ofs_old;
    signed char jnt_no;
    unsigned char jnt_kind;
    unsigned char jnt_info;
    unsigned int i;

    if (!(mFlag & 8)) {
        return 0;
    }
    if (!mpData) {
        return 0;
    }
    if (mFrame > mFrame_max) {
        mEnd_flag = 1;
        return 1;
    }
    for (i = 0; i < mJnt_cnt; i++) {
        jnt_no = mpJnt_no[i];
        jnt_info = mpJnt_info[i];
        if (jnt_no > pModel->mJnt_num - 1) {
            continue;
        }
        if (jnt_info & 8) {
            if (!mpModel2) {
                continue;
            }
            pJnt = &mpModel2->mpJnt[jnt_no];
            jnt_no = mJnt_ofs + jnt_no;
        } else {
            pJnt = &pModel->mpJnt[jnt_no];
        }
        jnt_kind = jnt_info;
        if (jnt_kind & 1) {
            diff_value_get(oya_pos, &mWork[i], mInit_need_flag | 2, mPos_rate_rev);
        } else if (jnt_kind & 2) {
            diff_value_get(pJnt->rot, &mWork[i], mInit_need_flag | 4, mRot_rate_rev);
            sceVu0CopyVector(ofs_old, pJnt->mat[3]);
            Vu0_make_matrix_XYZF(pJnt->mat, pJnt->rot);
            pJnt->mat[3][0] = pModel->mpJnt_ofs[jnt_no][0];
            pJnt->mat[3][1] = pModel->mpJnt_ofs[jnt_no][1];
            pJnt->mat[3][2] = pModel->mpJnt_ofs[jnt_no][2];
            pJnt->mat[3][3] = 1.0f;
        } else if (jnt_kind & 4) {
            diff_value_get(ofs_old, &mWork[i], mInit_need_flag | 2, mPos_rate_rev);
            Vu0CopyVectorMove(pJnt->mat[3], ofs_old);
            pJnt->mat[3][3] = 1.0f;
        }
    }
    mFrame++;
    if (mFrame > mFrame_max) {
        mEnd_flag = 1;
        return 1;
    }
    mInit_need_flag = 0;
    mEnd_flag = 0;
    mFrame_value_old = mFrame_value;
    mFrame_value = mpFrame_tbl[mFrame];
    return 0;
}

#endif

#endif
