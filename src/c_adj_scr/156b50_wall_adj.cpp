// Recovered from c_adj_scr.cpp: wall_adj at 0x156b50, 2260 bytes.

#ifndef RECOVERED_WALL_ADJ_CPP
#define RECOVERED_WALL_ADJ_CPP

// Recovered from c_adj_scr.cpp: wall_adj at 0x156b50, 2260 bytes.
// classADJ_SCR_CYLINDER::wall_adj: pushes every active form cylinder out of
// the wall triangles it touches (up to 17 passes), then on the last pass
// snaps mpPoint0 back to mpPoint1 and resets the form positions.
// The cylinder-offset and vec0 copies go through vcopy() and the last loop
// through form_pos_set(): retail puts their MoveI temporaries after the
// other copies' (depth-2 inline), which needs #pragma inline_depth(8).

#ifndef RECOVERED_WALL_ADJ_CYL_CPP
#define RECOVERED_WALL_ADJ_CYL_CPP

#pragma inline_depth(8)
#include "include/vu0.h"

extern "C" float cosf(float);
float Fpu_distance(float *v0, float *v1);

class classWORK_CORE;

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[0x28];
    unsigned int mFlag;                // +0x28
    classWORK_CORE *mpParent;          // +0x2c
    sceVu0FVECTOR mNormal;             // +0x30
    sceVu0FVECTOR mVertex[3];          // +0x40
};

struct ADJ_SCR_PRIM_EXCEPT_INFO {
    float mRad;                        // +0x00
    float mY_low;                      // +0x04
    float mY_high;                     // +0x08
    unsigned int mAttr;                // +0x0c
    unsigned int mFlag;                // +0x10
};

struct ADJ_SCR_FORM_WORK {
    signed char mActive;               // +0x00
    unsigned char _pad_1;
    unsigned char mCtrl;               // +0x02
    unsigned char _pad_3[0xd];
    float mRad;                        // +0x10
    float mHeight0;                    // +0x14
    float mHeight1;                    // +0x18
    unsigned int mInfo;                // +0x1c
    sceVu0FVECTOR mPos;                // +0x20
    sceVu0FVECTOR mPos_old;            // +0x30
    sceVu0FVECTOR mOfs;                // +0x40
};

class classADJ_SCR_MAN {
public:
    unsigned char _pad_0[0x20];
    float mGrid0_base[4];              // +0x20
    float mGrid1_base[4];              // +0x30
    short mGrid0_size;                 // +0x40
    short mGrid1_size;                 // +0x42
    int model_valid_check(void);
};

struct ADJ_SCR_OWNER {
    unsigned char _pad_0;
    unsigned char mType;               // +0x01
    unsigned char _pad_2[0xb2 - 2];
    short mAng_y;                      // +0xb2
};

class classADJ_SCR {
public:
    unsigned int gate_key_calc(void);
    void pick_up_wall_prim(float *pos, float *move_vec, ADJ_SCR_PRIM_EXCEPT_INFO *pExcept, unsigned int *pGrid_bit, int *pNum);
};

class classADJ_SCR_CYLINDER {
public:
    classADJ_SCR_MAN *mpManager;       // +0x00
    ADJ_SCR_OWNER *mpParent;           // +0x04
    float *mpPoint0;                   // +0x08
    float *mpPoint1;                   // +0x0c
    unsigned char _pad_10[4];
    int mForm_max;                     // +0x14
    int mForm_entry_num;               // +0x18
    ADJ_SCR_FORM_WORK *mpForm_work;    // +0x1c
    unsigned char _pad_20[4];
    classWORK_CORE *mpTouch;           // +0x24
    unsigned char _pad_28[8];
    sceVu0FVECTOR mPos0;               // +0x30
    sceVu0FVECTOR mPos0_org;           // +0x40
    sceVu0FVECTOR mPos1;               // +0x50
    unsigned char _pad_60[0x10];
    float mLength;                     // +0x70
    int wall_adj(int opt_flag);
    int prim_touch_check(ADJ_SCR_PRIM_POLY3 *pPoly3, float *point, ADJ_SCR_FORM_WORK *pForm);
    int adj_pos_calc_XZ(float *new_pos, float *is_pos, ADJ_SCR_FORM_WORK *pForm, ADJ_SCR_PRIM_POLY3 *pPoly, float *movvec);
    int adj_pos_calc_rot(float *new_pos, float *is_pos, ADJ_SCR_FORM_WORK *pForm, ADJ_SCR_PRIM_POLY3 *pPoly);
};

extern unsigned int DAT_004e4880[];
extern unsigned int DAT_004e5880[];

void Vu0_make_matrix_Y(float (*m)[4], short ang);
void Adj_scr_grid_bit_get(classADJ_SCR_MAN *pMan, float *min, float *max, int size, float *base, unsigned int *bit);

static inline void vcopy(float *d, float *s) { Vu0CopyVectorMoveI(d, s); }

static inline void ofs_calc(ADJ_SCR_OWNER *pOwner, float *ofs, float *src)
{
    vcopy(ofs, src);
    if (pOwner) {
        switch (pOwner->mType) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 8: {
            sceVu0FMATRIX mat;
            Vu0_make_matrix_Y(mat, pOwner->mAng_y);
            sceVu0ApplyMatrix(ofs, mat, src);
            break;
        }
        }
    }
}

static inline void form_pos_set(classADJ_SCR_CYLINDER *pCyl)
{
    ADJ_SCR_FORM_WORK *pForm;
    int work_loop;
    pForm = pCyl->mpForm_work;
    if (pForm) {
        for (work_loop = 0; work_loop < pCyl->mForm_max; work_loop++, pForm++) {
            if (!pForm->mActive) continue;
            {
                sceVu0FVECTOR ofs;
                float *pOfs = pForm->mOfs;
                ofs_calc(pCyl->mpParent, ofs, pOfs);
                sceVu0AddVector(pForm->mPos, pCyl->mpPoint0, ofs);
            }
        }
    }
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

int classADJ_SCR_CYLINDER::wall_adj(int opt_flag)
{
    ADJ_SCR_PRIM_EXCEPT_INFO except;
    ADJ_SCR_PRIM_POLY3 *pPoly3;
    ADJ_SCR_PRIM_POLY3 *pAdj_last;
    unsigned int *seqp1;
    unsigned int *seqp2;
    unsigned int model_grid_bit[3];
    unsigned int model_grid_bit_old[3];
    sceVu0FVECTOR point;
    sceVu0FVECTOR loop_old_pos;
    sceVu0FVECTOR movvec;
    sceVu0FVECTOR cylinder_ofs;
    sceVu0FVECTOR vec0;
    int info;
    int info2;
    int loop;
    int loop_x;
    int check_num[2];
    float dis;
    float ckrad;
    float thang;
    unsigned int gate_key;
    int work_loop;
    ADJ_SCR_FORM_WORK *pForm;
    int adj_flag;
    int adj_flag2;
    sceVu0FVECTOR gmin;
    sceVu0FVECTOR gmax;
    ADJ_SCR_OWNER *pOwner;

    info = 0;
    if (!mpManager) return 0;
    if (!mpManager->model_valid_check()) return 0;
    gate_key = ((classADJ_SCR *)this)->gate_key_calc();
    pForm = mpForm_work;
    for (work_loop = 0; work_loop < mForm_entry_num; work_loop++, pForm++) {
        pForm->mInfo = 0;
    }
    loop = 16;
    thang = cosf(2.3561945f);
    do {
        Vu0CopyVector(loop_old_pos, mpPoint0);
        adj_flag = 0;
        pForm = mpForm_work;
        for (work_loop = 0; work_loop < mForm_entry_num; work_loop++, pForm++) {
            if (!pForm->mActive) continue;
            adj_flag2 = 0;
            except.mY_low = pForm->mHeight0;
            except.mY_high = pForm->mHeight1;
            except.mAttr = gate_key;
            except.mFlag = opt_flag;
            pOwner = mpParent;
            vcopy(cylinder_ofs, pForm->mOfs);
            if (pOwner) {
                switch (pOwner->mType) {
                case 0:
                case 1:
                case 2:
                case 4:
                case 8: {
                    sceVu0FMATRIX mat;
                    Vu0_make_matrix_Y(mat, pOwner->mAng_y);
                    sceVu0ApplyMatrix(cylinder_ofs, mat, pForm->mOfs);
                    break;
                }
                }
            }
            sceVu0AddVector(mPos0, mpPoint0, cylinder_ofs);
            Vu0CopyVectorMoveI(mPos0_org, mPos0);
            mPos0[1] += 10.0f + pForm->mHeight1;
            Vu0CopyVectorMoveI(mPos1, pForm->mPos_old);
            mPos1[1] += 10.0f + pForm->mHeight1;
            mLength = pForm->mHeight0 - pForm->mHeight1;
            mPos0_org[1] += mLength;
            sceVu0SubVector(movvec, mPos0, pForm->mPos_old);
            movvec[1] = 0.0f;
            sceVu0Normalize(movvec, movvec);
            model_grid_bit[0] = 0;
            model_grid_bit[1] = 0;
            model_grid_bit[2] = 0;
            pAdj_last = 0;
            model_grid_bit_old[0] = model_grid_bit[0];
            model_grid_bit_old[1] = model_grid_bit[1];
            model_grid_bit_old[2] = model_grid_bit[2];
            dis = Fpu_distance(mPos0, pForm->mPos_old);
            if (dis < pForm->mRad) dis = pForm->mRad;
            Vu0CopyVectorMoveI(loop_old_pos, mPos0);
            gmin[0] = gmin[2] = -dis;
            gmin[1] = pForm->mHeight1;
            gmax[0] = gmax[2] = dis;
            gmax[1] = pForm->mHeight0;
            sceVu0AddVector(gmin, gmin, mPos0);
            sceVu0AddVector(gmax, gmax, mPos0);
            Adj_scr_grid_bit_get(mpManager, gmin, gmax, mpManager->mGrid0_size, mpManager->mGrid0_base, model_grid_bit);
            if (model_grid_bit_old[0] != model_grid_bit[0] || model_grid_bit_old[2] != model_grid_bit[2]) {
                except.mRad = 5.0f + dis;
                ((classADJ_SCR *)this)->pick_up_wall_prim(mPos0, movvec, &except, model_grid_bit, check_num);
            }
            loop_x = check_num[0];
            seqp1 = DAT_004e4880;
            while (loop_x--) {
                pPoly3 = (ADJ_SCR_PRIM_POLY3 *)*seqp1++;
                if (pPoly3 == pAdj_last) continue;
                if (!prim_touch_check(pPoly3, point, pForm)) continue;
                if (pPoly3->mFlag & 4) {
                    info |= 0x80000004;
                    pForm->mInfo |= 0x80000004;
                    vcopy(vec0, point);
                    vec0[1] -= 2.0f + (pForm->mHeight0 + pForm->mHeight1);
                    mpPoint0[1] = vec0[1];
                    mPos0[1] = vec0[1];
                    Vu0CopyVectorMoveI(mPos0_org, mPos0);
                    mPos0[1] += 10.0f + pForm->mHeight1;
                } else {
                    info |= 0x80000001;
                    pForm->mInfo |= 0x80000001;
                    if (!(pForm->mCtrl & 2)) {
                        adj_pos_calc_XZ(mPos0, point, pForm, pPoly3, movvec);
                    } else {
                        adj_pos_calc_rot(mPos0, point, pForm, pPoly3);
                    }
                }
                if (pPoly3->mFlag & 0x10) {
                    mpTouch = pPoly3->mpParent;
                    info2 = 64;
                } else {
                    info2 = 0;
                }
                adj_flag = 1;
                pAdj_last = pPoly3;
                info |= info2;
                pForm->mInfo |= info2;
                adj_flag2 = 1;
                mPos0_org[0] = mPos0[0];
                mPos0_org[2] = mPos0[2];
                mPos0_org[3] = mPos0[3];
            }
            loop_x = check_num[1];
            seqp2 = DAT_004e5880;
            while (loop_x--) {
                pPoly3 = (ADJ_SCR_PRIM_POLY3 *)*seqp2++;
                if (pPoly3 == pAdj_last) continue;
                if (!prim_touch_check(pPoly3, point, pForm)) continue;
                info |= 0x80000001;
                pForm->mInfo |= 0x80000001;
                if (pPoly3->mFlag & 4) {
                    info |= 0x80000004;
                    pForm->mInfo |= 0x80000004;
                    vcopy(vec0, point);
                    vec0[1] -= 2.0f + (pForm->mHeight0 + pForm->mHeight1);
                    mpPoint0[1] = vec0[1];
                    mPos0[1] = vec0[1];
                    Vu0CopyVectorMoveI(mPos0_org, mPos0);
                    mPos0[1] += 10.0f + pForm->mHeight1;
                } else {
                    pForm->mInfo |= 0x80000001;
                    info |= 0x80000001;
                    if (!(pForm->mCtrl & 2)) {
                        adj_pos_calc_XZ(mPos0, point, pForm, pPoly3, movvec);
                    } else {
                        adj_pos_calc_rot(mPos0, point, pForm, pPoly3);
                    }
                }
                if (pPoly3->mFlag & 0x10) {
                    mpTouch = pPoly3->mpParent;
                    info2 = 64;
                } else {
                    info2 = 0;
                }
                adj_flag = 1;
                pAdj_last = pPoly3;
                info |= info2;
                pForm->mInfo |= info2;
                adj_flag2 = 1;
                mPos0_org[0] = mPos0[0];
                mPos0_org[2] = mPos0[2];
                mPos0_org[3] = mPos0[3];
            }
            mPos0[1] = mpPoint0[1];
            Vu0CopyVectorMoveI(pForm->mPos, mPos0);
            if (adj_flag2) {
                sceVu0SubVector(mpPoint0, mPos0, cylinder_ofs);
            }
        }
        ckrad = ABS(mpPoint0[2] - loop_old_pos[2]);
        ckrad = ABS(mpPoint0[0] - loop_old_pos[0]);
    } while (adj_flag && loop--);
    if (loop <= 0 && adj_flag) {
        sceVu0CopyVector(mpPoint0, mpPoint1);
        form_pos_set(this);
        info |= 0x10000000;
    }
    return info;
}

#endif

#endif
