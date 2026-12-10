// Recovered from c_motion_spline.cpp: move at 0x241260, 1088 bytes.
// classMOTION_SPLINE::move; late-propagated type local for work_get, float zero local for c.eq order

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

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

class classMODEL {
public:
    unsigned char _pad_0[0x10];
    sceVu0FMATRIX mMatrix;         // +0x10
};

class classMOTION_SPLINE {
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
    unsigned int move(float * oya_pos);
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

extern sceVu0FMATRIX * DAT_004b0d70 __attribute__((section(".sdata")));
#define MOT_MAT_TBL (&DAT_004b0d70)

extern "C" unsigned int move_sub(classMOTION_SPLINE *, SPLINE_MOTION_WORK *, void *, float *);
extern "C" float Vu0_vector_length(float *);
extern "C" void sceVu0InterVectorXYZ(float *, float *, float *, float);
extern "C" void sceVu0Normalize(float *, float *);
extern "C" void sceVu0AddVector(float *, float *, float *);

unsigned int classMOTION_SPLINE::move(float * oya_pos)
{
    classMODEL * pModel = mpModel;
    SLOPE_ADJ_WORK * pSlp = mpSlp;
    unsigned int regist_num = 0;
    unsigned int i;
    SPLINE_MOTION_WORK * pSmw_main;
    SPLINE_MOTION_WORK * pSmw_blend;
    sceVu0FVECTOR local_sub;
    sceVu0FVECTOR world_sub;
    sceVu0FVECTOR old_pos;
    unsigned int type;

    for (i = 0; i < mRegist_num; i++) {
        SPLINE_MOTION_WORK * pSmw = &mpSpline_motion_work[i];
        if (pSmw->attr & 8) {
            regist_num++;
            pSmw->seq = move_sub(this, pSmw, MOT_MAT_TBL[(pSmw->attr & 2) >> 1], oya_pos);
            sceVu0CopyMatrix(mMat[pSmw->attr & 3], MOT_MAT_TBL[(pSmw->attr & 2) >> 1][mMat_no]);
        }
    }
    type = 0;
    pSmw_main = work_get(type);
    if (!pSmw_main) {
        return regist_num;
    }
    ma8 = pSmw_main->seq;
    mb3 = mb2;
    mb2 = pSmw_main->m2e5;
    mac = pSmw_main->frame >> 8;
    mb0 = pSmw_main->frame_max >> 8;
    m9c = pSmw_main->m30c;
    ma0 = pSmw_main->m310;
    m8c = pSmw_main->m2d0;
    m94 = pSmw_main->rate;
    m90 = pSmw_main->frame_rate;
    m98 = pSmw_main->attr;
    type = 2;
    pSmw_blend = work_get(type);
    if (!pSmw_main) {
        return regist_num;
    }
    if (!(pSmw_main->attr & 8)) {
        return regist_num;
    }
    if (pSmw_main->attr & 0x40) {
        sceVu0CopyVector(local_sub, pSmw_main->sub);
        if (pSmw_blend && (pSmw_blend->attr & 8)) {
            if (pSmw_blend->attr & 0x200) {
                sceVu0InterVectorXYZ(local_sub, pSmw_blend->sub, pSmw_main->sub, pSmw_blend->rate);
            } else if (pSmw_blend->attr & 0x400) {
                float rate = pSmw_blend->rate;
                float distance_main = Vu0_vector_length(pSmw_main->sub);
                float distance_blend = Vu0_vector_length(pSmw_blend->sub);
                float distance = rate * distance_blend + (1.0f - rate) * distance_main;
                sceVu0InterVectorXYZ(local_sub, pSmw_blend->sub, pSmw_main->sub, rate);
                sceVu0Normalize(local_sub, local_sub);
                sceVu0ScaleVector(local_sub, local_sub, distance);
            }
        }
        if (pSmw_main->attr & 0x100) {
            float rate = pSmw_main->rate;
            float zero = 0.0f; if (rate != zero) {
                sceVu0InterVectorXYZ(local_sub, local_sub, pSmw_main->sub_end, rate / pSmw_main->frame_rate);
            }
        }
        if (mAttr & 0x40) {
            pSlp = 0;
        }
        local_sub[3] = 0.0f;
        sceVu0CopyVector(old_pos, oya_pos);
        if (pSlp) {
            old_pos[1] += pSlp->ofs_y;
        }
        sceVu0ApplyMatrix(world_sub, pModel->mMatrix, local_sub);
        sceVu0AddVector(oya_pos, old_pos, world_sub);
        if (pSlp && (mAttr & 0x200) && !(mAttr & 0x100)) {
            local_sub[0] = local_sub[0] * pSlp->scale_x;
            local_sub[1] = local_sub[1];
            local_sub[2] = local_sub[2] * pSlp->scale_z;
            ((int *)local_sub)[3] = 0;
            sceVu0ApplyMatrix(world_sub, pModel->mMatrix, local_sub);
            sceVu0AddVector(oya_pos, old_pos, world_sub);
        }
        sceVu0CopyVector(mWorld_sub, world_sub);
    }
    return regist_num;
}

#endif
