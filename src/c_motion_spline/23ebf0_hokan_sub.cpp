// Recovered from c_motion_spline.cpp: hokan_sub at 0x23ebf0, 628 bytes.
// hokan_sub: idx read from pSmw->mAttr directly, decl order sets spill slots (shuffle found it)

#ifndef RECOVERED_HOKAN_SUB_CPP
#define RECOVERED_HOKAN_SUB_CPP

// classMOTION_SPLINE::hokan_sub (0x23ebf0): blends every joint of the
// model (and of the attached model, from its joint offset) from the stored
// matrices toward the new ones. Joint flags pick which joints take part
// when the work asks for upper or lower body only. Counts the blend down.

#include "include/vu0.h"

struct _JNT_WK {
    unsigned char _pad_0[0xd6];
    unsigned short mFlag;       // +0xd6
    unsigned char _pad_d8[8];
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;    // +0x6a
    unsigned char _pad_6c[0x14];
    _JNT_WK *mpJnt;             // +0x80
};

struct SPLINE_MOTION_WORK {
    unsigned char _pad_0[0x2dc];
    unsigned int mAttr;         // +0x2dc
    unsigned char _pad_2e0[0x308 - 0x2e0];
    float mHokan_frame;         // +0x308
};

class classMOTION_BASE {
public:
    unsigned char _pad_0[0x54];
    classMODEL *mpSub_model;    // +0x54
    unsigned char _pad_58[0xb6 - 0x58];
    unsigned char mSub_jnt_top; // +0xb6

    void hokan_matrix(float (*pM0)[4][4], float (*pM1)[4][4], float (*pM2)[4][4], float rate,
                      unsigned int main_axis_no, unsigned int calc_axis_no);
};

class classMOTION_SPLINE : public classMOTION_BASE {
public:
    void hokan_sub(classMODEL *, SPLINE_MOTION_WORK *, float);
};

extern float (*DAT_00458e00[2][3])[4][4];

void classMOTION_SPLINE::hokan_sub(classMODEL *pModel, SPLINE_MOTION_WORK *pSmw, float rate)
{
    unsigned int attr;
    float (*pCreate_mat)[4][4];
    float (*pLmat)[4][4];
    float (*pHokan_mat)[4][4];
    unsigned int ctr;
    int idx;

    attr = pSmw->mAttr;
    idx = (pSmw->mAttr & 2) >> 1;
    pHokan_mat = DAT_00458e00[idx][0];
    pLmat = DAT_00458e00[idx][1];
    pCreate_mat = DAT_00458e00[idx][2];
    for (ctr = 0; ctr < pModel->mJnt_num; ctr++) {
        unsigned short flag = pModel->mpJnt[ctr].mFlag;
        if (!(flag & 1)) {
            if (attr & 5) {
                if (attr & 4) {
                    if (!(flag & 4)) {
                        continue;
                    }
                } else if (!(flag & 2)) {
                    continue;
                }
            }
            hokan_matrix(&pCreate_mat[ctr], &pHokan_mat[ctr], &pLmat[ctr], rate, 0, 1);
        }
    }
    if (mpSub_model) {
        for (ctr = 0; ctr < mpSub_model->mJnt_num; ctr++) {
            unsigned short flag = mpSub_model->mpJnt[ctr].mFlag;
            if (!(flag & 1)) {
                if (attr & 5) {
                    if (attr & 4) {
                        if (!(flag & 4)) {
                            continue;
                        }
                    } else if (!(flag & 2)) {
                        continue;
                    }
                }
                hokan_matrix(&pCreate_mat[ctr + mSub_jnt_top], &pHokan_mat[ctr + mSub_jnt_top],
                             &pLmat[ctr + mSub_jnt_top], rate, 0, 1);
            }
        }
    }
    pSmw->mHokan_frame -= 1.0f;
}

#endif
