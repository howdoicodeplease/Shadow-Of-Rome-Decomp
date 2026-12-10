// Recovered from c_motion_spline.cpp: ik_blend at 0x23f6c0, 1212 bytes.
// classMOTION_SPLINE::ik_blend; #pragma bool off for unmasked && value, IK_INFO axis bitfields

#ifndef RECOVERED_IK_BLEND_CPP
#define RECOVERED_IK_BLEND_CPP

// The && result is stored unmasked in upper_find_flag; with C++ bool on, MWCC adds andi 0xff.
#pragma bool off
#include "include/vu0.h"

struct IK_INFO {
    unsigned char _pad_0[0x40];
    float len_max;                 // +0x40
    unsigned char _pad_44[0x6f - 0x44];
    unsigned char main_axis : 4;   // +0x6f
    unsigned char calc_axis : 4;
};

struct IK_SUB {
    sceVu0FMATRIX mat;             // +0x00
    unsigned char _pad_40[0x40];
    sceVu0FVECTOR pos;             // +0x80
    sceVu0FVECTOR vec;             // +0x90
};

struct IK_WORK {
    unsigned char _pad_0[0x40];
    IK_SUB sub;                    // +0x40
    unsigned int attr;             // +0xe0
    unsigned char _pad_e4[0x100 - 0xe4];
};

struct SPLINE_MOTION_WORK {
    unsigned char _pad_0[0x2c0];
    IK_WORK * pIk_work;            // +0x2c0
    unsigned char _pad_2c4[0x2dc - 0x2c4];
    unsigned int attr;             // +0x2dc
    unsigned char _pad_2e0[0x308 - 0x2e0];
    float rate;                    // +0x308
    unsigned char _pad_30c[0x330 - 0x30c];
};

class classMOTION_BASE {
public:
    void hokan_matrix(void * pM0, void * pM1, void * pM2, float rate, unsigned int main_axis_no, unsigned int calc_axis_no);
};

extern "C" float Vu0_vector_length(float *);
extern "C" void sceVu0SubVector(float *, float *, float *);
extern "C" void sceVu0AddVector(float *, float *, float *);
extern "C" void sceVu0Normalize(float *, float *);
extern "C" void sceVu0ScaleVector(float *, float *, float);
extern "C" void sceVu0InterVectorXYZ(float *, float *, float *, float);

class classMOTION_SPLINE : public classMOTION_BASE {
public:
    unsigned char _pad_0[0x1d0];
    SPLINE_MOTION_WORK * mpSpline_motion_work; // +0x1d0
    IK_INFO * mpIk_info;           // +0x1d4
    unsigned char _pad_1d8[0x1f4 - 0x1d8];
    unsigned char mRegist_num;     // +0x1f4
    unsigned char mIk_num;         // +0x1f5
    unsigned char mMat_no;         // +0x1f6
    signed char mJnt_no;           // +0x1f7
    signed char mMotion_work_no_tbl[4]; // +0x1f8
    void ik_blend(void);
    SPLINE_MOTION_WORK * work_get(unsigned int type)
    {
        int idx = mMotion_work_no_tbl[type & 3];
        SPLINE_MOTION_WORK * p;
        if (idx < 0) {
            p = 0;
        } else {
            p = &mpSpline_motion_work[idx];
        }
        return p;
    }
};

void classMOTION_SPLINE::ik_blend(void)
{
    SPLINE_MOTION_WORK * pSmw_main;
    SPLINE_MOTION_WORK * pSmw_blend;
    float rate;
    unsigned int j;
    unsigned int upper_find_flag;

    if (mRegist_num < 2) {
        return;
    }
    pSmw_main = work_get(0);
    pSmw_blend = work_get(2);
    if (pSmw_main && pSmw_blend && (pSmw_main->attr & 8) && (pSmw_blend->attr & 8)) {
        rate = pSmw_blend->rate;
    for (j = 0; j < mIk_num; j++) {
        IK_WORK * pBlend;
        IK_WORK * pMain;
        IK_INFO * pInfo;
        sceVu0FVECTOR vec;
        float len_main;
        float len_blend;
        float len;
        pMain = &pSmw_main->pIk_work[j];
        if (!(pMain->attr & 1)) continue;
        pBlend = &pSmw_blend->pIk_work[j];
        if (!(pBlend->attr & 1)) continue;
        {
        IK_SUB * p0 = &pMain->sub;
        IK_SUB * p1 = &pBlend->sub;
        pInfo = &mpIk_info[j];
        sceVu0SubVector(vec, p0->mat[3], p0->pos);
        len_main = Vu0_vector_length(vec);
        sceVu0SubVector(vec, p1->mat[3], p1->pos);
        len_blend = Vu0_vector_length(vec);
        len = len_main * (1.0f - rate) + len_blend * rate;
        if (len > pInfo->len_max) len = pInfo->len_max;
        sceVu0InterVectorXYZ(p0->pos, p1->pos, p0->pos, rate);
        sceVu0InterVectorXYZ(p0->vec, p1->vec, p0->vec, rate);
        hokan_matrix(p0->mat, p1->mat, p0->mat, rate, pInfo->main_axis, pInfo->calc_axis);
        sceVu0SubVector(vec, p0->mat[3], p0->pos);
        sceVu0Normalize(vec, vec);
        sceVu0ScaleVector(vec, vec, len);
        sceVu0AddVector(p0->mat[3], p0->pos, vec);
        }
    }
    }
    pSmw_main = work_get(1);
    pSmw_blend = work_get(3);
    if (!pSmw_blend) {
        return;
    }
    if (!(pSmw_blend->attr & 8)) {
        return;
    }
    upper_find_flag = pSmw_main && (pSmw_main->attr & 8);
    if (!upper_find_flag) {
        pSmw_main = work_get(0);
        if (pSmw_main && (pSmw_main->attr & 8)) {
            upper_find_flag = 1;
        }
    }
    if (!upper_find_flag) {
        return;
    }
    rate = pSmw_blend->rate;
    for (j = 0; j < mIk_num; j++) {
        IK_WORK * pBlend;
        IK_WORK * pMain;
        IK_INFO * pInfo;
        sceVu0FVECTOR vec;
        float len_main;
        float len_blend;
        float len;
        pMain = &pSmw_main->pIk_work[j];
        if (!(pMain->attr & 1)) continue;
        pBlend = &pSmw_blend->pIk_work[j];
        if (!(pBlend->attr & 1)) continue;
        {
        IK_SUB * p0 = &pMain->sub;
        IK_SUB * p1 = &pBlend->sub;
        pInfo = &mpIk_info[j];
        sceVu0SubVector(vec, p0->mat[3], p0->pos);
        len_main = Vu0_vector_length(vec);
        sceVu0SubVector(vec, p1->mat[3], p1->pos);
        len_blend = Vu0_vector_length(vec);
        len = len_main * (1.0f - rate) + len_blend * rate;
        if (len > pInfo->len_max) len = pInfo->len_max;
        sceVu0InterVectorXYZ(p0->pos, p1->pos, p0->pos, rate);
        sceVu0InterVectorXYZ(p0->vec, p1->vec, p0->vec, rate);
        hokan_matrix(p0->mat, p1->mat, p0->mat, rate, pInfo->main_axis, pInfo->calc_axis);
        sceVu0SubVector(vec, p0->mat[3], p0->pos);
        sceVu0Normalize(vec, vec);
        sceVu0ScaleVector(vec, vec, len);
        sceVu0AddVector(p0->mat[3], p0->pos, vec);
        }
    }
}

#endif
