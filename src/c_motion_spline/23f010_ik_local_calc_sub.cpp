// Recovered from c_motion_spline.cpp: ik_local_calc_sub at 0x23f010, 1700 bytes.
// classMOTION_SPLINE::ik_local_calc_sub; FUN_0011f828 is acosf

#ifndef RECOVERED_IK_LOCAL_CALC_SUB_CPP
#define RECOVERED_IK_LOCAL_CALC_SUB_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classADJ_SCR_LINE {
public:
    unsigned char _pad_0[0xa0];
    void init_direct(classADJ_SCR_MAN * pManager, float * pos0, float upper, float lower, void * pParent);
    int floor_check(float * pY);
};

class classIK_AREA {
public:
    void * mpTop;
    unsigned char check(float * pos, float * oya_pos);
};

struct IK_INFO {
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR ofs;             // +0x10
    sceVu0FVECTOR ofs2;            // +0x20
    unsigned char _pad_30[0x10];
    float len_max;                 // +0x40
    float len_a;                   // +0x44
    float len_b;                   // +0x48
    float len_c;                   // +0x4c
    float len_d;                   // +0x50
    float rot_rate0;               // +0x54
    float rot_rate1;               // +0x58
    unsigned char _pad_5c[4];
    unsigned int attr;             // +0x60
    unsigned char _pad_64[4];
    unsigned char jnt0;            // +0x68
    unsigned char jnt1;            // +0x69
    unsigned char jnt2;            // +0x6a
    unsigned char _pad_6b[2];
    unsigned char jnt_p1;          // +0x6d
    unsigned char _pad_6e[2];
};

struct IK_POS_WORK {
    sceVu0FMATRIX mat;             // +0x00
    sceVu0FMATRIX oya_mat;         // +0x40
    sceVu0FVECTOR pos;             // +0x80
    sceVu0FVECTOR up;              // +0x90
};

struct IK_WORK {
    unsigned char _pad_0[0x14];
    float ofs_y;                   // +0x14
    unsigned char _pad_18[0x30 - 0x18];
    sceVu0FVECTOR rot;             // +0x30
    IK_POS_WORK pos_work;          // +0x40
};

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[0x20];
    float mFloor_a;                // +0x20
    float mFloor_b;                // +0x24
    float mFloor_c;                // +0x28
    float mFloor_d;                // +0x2c
    int mFloor_flag;               // +0x30
    unsigned int mAttr;            // +0x34
    unsigned char _pad_38[0x1e4 - 0x38];
    float mFloor_limit;            // +0x1e4
    float mFloor_lower;            // +0x1e8
    float mFloor_upper;            // +0x1ec
    void ik_local_calc_sub(IK_INFO * pInfo, IK_WORK * pWork, float (*pLmat_top)[4][4], float * oya_pos);
};

extern classIK_AREA DAT_004b1f40 __attribute__((section(".sdata")));
extern classADJ_SCR_MAN DAT_004c8a60;

extern "C" float acosf(float);
extern "C" float Vu0_vector_length(float *);
extern "C" void Vu0_make_matrix_XYZF(float (*)[4], float *);
extern "C" void sceVu0SubVector(float *, float *, float *);
extern "C" void sceVu0OuterProduct(float *, float *, float *);
extern "C" void sceVu0Normalize(float *, float *);
extern "C" void sceVu0UnitMatrix(float (*)[4]);
extern "C" void sceVu0RotMatrixX(float (*)[4], float (*)[4], float);
extern "C" void sceVu0RotMatrixY(float (*)[4], float (*)[4], float);
extern "C" void sceVu0MulMatrix(float (*)[4], float (*)[4], float (*)[4]);
extern "C" void sceVu0InversMatrix(float (*)[4], float (*)[4]);

void classMOTION_SPLINE::ik_local_calc_sub(IK_INFO * pInfo, IK_WORK * pWork, float (*pLmat_top)[4][4], float * oya_pos)
{
    sceVu0FMATRIX wmat_base_end;
    sceVu0FMATRIX wmat_base;
    sceVu0FMATRIX wmat_rot;
    sceVu0FMATRIX wmat_base_p1;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR base_end_vec;
    sceVu0FVECTOR base_up_vec;
    sceVu0FVECTOR vec_x;
    sceVu0FVECTOR vec_y;
    sceVu0FVECTOR vec_z;
    int jnt_info;
    float rot[2];
    float dis;
    float floor_y;
    unsigned int over_flg;
    IK_POS_WORK * pPos_work;
    float (*pWmat_rot_oya)[4];
    classADJ_SCR_LINE floor_at;
    unsigned int flg;

    pPos_work = &pWork->pos_work;
    if (pInfo->attr & 4) {
        flg = 1;
        if (DAT_004b1f40.mpTop) {
            flg = DAT_004b1f40.check(pPos_work->mat[3], oya_pos);
        }
        if (flg && !(mAttr & 8) && !(pInfo->attr & 0x10) && mFloor_flag) {
            if (mAttr & 0x10) {
                floor_y = mFloor_b * (-mFloor_a * pPos_work->mat[3][0] - mFloor_c * pPos_work->mat[3][2] - mFloor_d);
                floor_y += pWork->ofs_y;
            } else {
                floor_at.init_direct(&DAT_004c8a60, pPos_work->mat[3], mFloor_upper, mFloor_lower, 0);
                if (floor_at.floor_check(&floor_y)) {
                    floor_y += pWork->ofs_y;
                } else {
                    floor_y = pPos_work->mat[3][1];
                }
            }
            if (!(mAttr & 0x20) && !(pInfo->attr & 8)) {
                if (oya_pos[1] + mFloor_limit < floor_y) {
                    floor_y = oya_pos[1] + mFloor_limit;
                }
            }
            pPos_work->mat[3][1] = floor_y;
        }
    }
    if (pInfo->attr & 0x200) {
        sceVu0SubVector(base_end_vec, pPos_work->mat[3], pPos_work->pos);
        sceVu0SubVector(base_up_vec, pPos_work->pos, pPos_work->up);
    } else {
        sceVu0SubVector(base_end_vec, pPos_work->pos, pPos_work->mat[3]);
        sceVu0SubVector(base_up_vec, pPos_work->pos, pPos_work->up);
    }
    dis = Vu0_vector_length(base_end_vec);
    if (dis < pInfo->len_max) {
        rot[0] = (pInfo->len_a + dis * dis) / (pInfo->len_b * dis);
        rot[1] = pInfo->len_d * (pInfo->len_c - dis * dis);
        if (rot[0] < -1.0f) rot[0] = -1.0f;
        if (rot[0] > 1.0f) rot[0] = 1.0f;
        if (rot[1] < -1.0f) rot[1] = -1.0f;
        if (rot[1] > 1.0f) rot[1] = 1.0f;
        rot[0] = -acosf(rot[0]);
        rot[1] = 3.1415927f - acosf(rot[1]);
        over_flg = 0;
        rot[0] *= pInfo->rot_rate0;
        rot[1] *= pInfo->rot_rate1;
    } else {
        rot[1] = rot[0] = 0.0f;
        over_flg = 1;
    }
    if (pInfo->attr & 4) {
        sceVu0OuterProduct(vec_z, base_up_vec, base_end_vec);
        sceVu0OuterProduct(vec_x, base_end_vec, vec_z);
        sceVu0Normalize(wmat_base_end[0], vec_x);
        sceVu0Normalize(wmat_base_end[1], base_end_vec);
        sceVu0Normalize(wmat_base_end[2], vec_z);
        sceVu0CopyVector(wmat_base_end[3], pPos_work->pos);
        sceVu0UnitMatrix(wmat_base);
        sceVu0RotMatrixX(wmat_rot, wmat_base, rot[1]);
        sceVu0RotMatrixX(wmat_base, wmat_base, rot[0]);
    } else {
        sceVu0OuterProduct(vec_z, base_end_vec, base_up_vec);
        sceVu0OuterProduct(vec_y, vec_z, base_end_vec);
        sceVu0Normalize(wmat_base_end[0], base_end_vec);
        sceVu0Normalize(wmat_base_end[1], vec_y);
        sceVu0Normalize(wmat_base_end[2], vec_z);
        sceVu0CopyVector(wmat_base_end[3], pPos_work->pos);
        sceVu0UnitMatrix(wmat_base);
        sceVu0RotMatrixY(wmat_rot, wmat_base, rot[1]);
        sceVu0RotMatrixY(wmat_base, wmat_base, rot[0]);
    }
    sceVu0CopyVector(wmat_rot[3], pInfo->ofs);
    sceVu0MulMatrix(wmat_rot, wmat_base, wmat_rot);
    sceVu0MulMatrix(wmat_base, wmat_base_end, wmat_base);
    sceVu0MulMatrix(wmat_rot, wmat_base_end, wmat_rot);
    if (pInfo->attr & 4) {
        sceVu0InversMatrix(mat, pPos_work->oya_mat);
        sceVu0MulMatrix(pLmat_top[pInfo->jnt0], mat, wmat_base);
        pWmat_rot_oya = wmat_base;
        if (!(pInfo->attr & 0x800)) {
            sceVu0CopyVector(pPos_work->mat[0], wmat_rot[0]);
            sceVu0CopyVector(pPos_work->mat[1], wmat_rot[1]);
            sceVu0CopyVector(pPos_work->mat[2], wmat_rot[2]);
        }
    } else if (pInfo->attr & 0x40) {
        sceVu0InversMatrix(mat, pPos_work->oya_mat);
        sceVu0MulMatrix(pLmat_top[pInfo->jnt0], mat, wmat_base);
        Vu0_make_matrix_XYZF(mat, pWork->rot);
        sceVu0MulMatrix(pLmat_top[pInfo->jnt0], pLmat_top[pInfo->jnt0], mat);
        sceVu0CopyMatrix(wmat_base_p1, wmat_base);
        sceVu0CopyVector(wmat_base_p1[3], wmat_rot[3]);
        sceVu0MulMatrix(mat, pPos_work->oya_mat, pLmat_top[pInfo->jnt0]);
        sceVu0InversMatrix(mat, mat);
        sceVu0MulMatrix(pLmat_top[pInfo->jnt_p1], mat, wmat_base_p1);
        pWmat_rot_oya = wmat_base_p1;
    } else {
        sceVu0InversMatrix(mat, pPos_work->oya_mat);
        sceVu0MulMatrix(pLmat_top[pInfo->jnt0], mat, wmat_base);
        Vu0_make_matrix_XYZF(mat, pWork->rot);
        sceVu0MulMatrix(pLmat_top[pInfo->jnt0], pLmat_top[pInfo->jnt0], mat);
        sceVu0MulMatrix(wmat_base, pPos_work->oya_mat, pLmat_top[pInfo->jnt0]);
        pWmat_rot_oya = wmat_base;
    }
    if (over_flg) {
        sceVu0InversMatrix(mat, wmat_rot);
        sceVu0MulMatrix(mat, mat, pPos_work->mat);
        sceVu0CopyVector(mat[3], pInfo->ofs2);
        sceVu0MulMatrix(pPos_work->mat, wmat_rot, mat);
    }
    sceVu0InversMatrix(mat, pWmat_rot_oya);
    sceVu0MulMatrix(pLmat_top[pInfo->jnt1], mat, wmat_rot);
    sceVu0InversMatrix(mat, wmat_rot);
    sceVu0MulMatrix(pLmat_top[pInfo->jnt2], mat, pPos_work->mat);
}

#endif
