// Recovered from c_adj_scr.cpp: touch_check at 0x157430, 1156 bytes.
// Cylinder collider against wall/floor triangles and floor height.

// Recovered from c_adj_scr.cpp: classADJ_SCR_CYLINDER::touch_check at 0x157430, 1156 bytes.
// Collision test for a cylinder collider. For every active form work entry
// it places the cylinder (its offset turned by the parent's Y angle for the
// object types that rotate), builds the cylinder's two end points and grid
// bitmap, then with opt_flag & 1 tests it against every wall/floor triangle
// of every model whose grid cells overlap, and with opt_flag & 2 runs a
// floor height check down the cylinder's axis. Hits are recorded in the
// form work's info bits and returned together.

#ifndef RECOVERED_TOUCH_CHECK_CPP
#define RECOVERED_TOUCH_CHECK_CPP

#include "include/vu0.h"

class classWORK_CORE;

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[4];
    ADJ_SCR_PRIM_POLY3 *mpNext;        // +0x04
    unsigned char _pad_8[8];
    unsigned int mGrid0[3];            // +0x10
    unsigned int mGrid1[3];            // +0x1c
    unsigned int mFlag;                // +0x28
    classWORK_CORE *mpParent;          // +0x2c
    sceVu0FVECTOR mNormal;             // +0x30
    sceVu0FVECTOR mVertex[3];          // +0x40
};

struct ADJ_SCR_MODEL_WORK {
    unsigned char _pad_0[8];
    ADJ_SCR_PRIM_POLY3 *mpPrim;        // +0x08
    unsigned char _pad_c[0xc];
    ADJ_SCR_MODEL_WORK *mpNext;        // +0x18
};

struct ADJ_SCR_FORM_WORK {
    signed char mActive;               // +0x00
    unsigned char _pad_1[0xf];
    float mRad;                        // +0x10
    float mHeight0;                    // +0x14
    float mHeight1;                    // +0x18
    unsigned int mInfo;                // +0x1c
    unsigned char _pad_20[0x20];
    sceVu0FVECTOR mOfs;                // +0x40
};

class classADJ_SCR_MAN {
public:
    unsigned char _pad_0[0x20];
    float mGrid0_base[4];              // +0x20
    float mGrid1_base[4];              // +0x30
    short mGrid0_size;                 // +0x40
    short mGrid1_size;                 // +0x42
    unsigned char _pad_44[0x58 - 0x44];
    ADJ_SCR_MODEL_WORK *mpModel_work;  // +0x58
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
};

class classADJ_SCR_CYLINDER {
public:
    classADJ_SCR_MAN *mpManager;       // +0x00
    ADJ_SCR_OWNER *mpParent;           // +0x04
    float *mpPoint0;                   // +0x08
    float *mpPoint1;                   // +0x0c
    unsigned char _pad_10[8];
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
    int touch_check(int opt_flag);
    int prim_touch_check(ADJ_SCR_PRIM_POLY3 *pPrim, float *point, ADJ_SCR_FORM_WORK *pForm);
};

extern "C" {
void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
void sceVu0AddVector(float *v0, float *v1, float *v2);
}
void Vu0_make_matrix_Y(float (*m)[4], short ang);
void Adj_scr_grid_bit_get(classADJ_SCR_MAN *pMan, float *min, float *max, int size, float *base, unsigned int *bit);
int poly_far_check_1(ADJ_SCR_PRIM_POLY3 *pPrim, float *pos, float rad);
int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *pMan, float *pos0, float *pos1, float *point, float *norm);

static inline int height_check(ADJ_SCR_PRIM_POLY3 *pPrim, float *pos, float h0, float h1)
{
    if (pos[1] + h0 < pPrim->mVertex[0][1] && pos[1] + h0 < pPrim->mVertex[1][1] && pos[1] + h0 < pPrim->mVertex[2][1]) return 0;
    if (pos[1] + h1 > pPrim->mVertex[0][1] && pos[1] + h1 > pPrim->mVertex[1][1] && pos[1] + h1 > pPrim->mVertex[2][1]) return 0;
    return 1;
}

int classADJ_SCR_CYLINDER::touch_check(int opt_flag)
{
    ADJ_SCR_MODEL_WORK *pModel_work;
    ADJ_SCR_PRIM_POLY3 *pCkprim;
    ADJ_SCR_PRIM_POLY3 *pPoly3;
    sceVu0FVECTOR point;
    sceVu0FVECTOR norm;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR cylinder_ofs;
    unsigned int model_grid_bit[3];
    int touch_bit;
    int info;
    int work_loop;
    int is_flag;
    int attr;
    float ckrad;
    unsigned int gate_key;
    ADJ_SCR_FORM_WORK *pForm;
    sceVu0FVECTOR gmin;
    sceVu0FVECTOR gmax;
    ADJ_SCR_OWNER *pOwner;

    info = 0;
    if (!mpManager) return 0;
    if (!mpManager->model_valid_check()) return 0;
    gate_key = ((classADJ_SCR *)this)->gate_key_calc();
    pForm = mpForm_work;
    for (work_loop = 0; work_loop < mForm_entry_num; work_loop++, pForm++) {
        if (!pForm->mActive) continue;
        pForm->mInfo = 0;
        pOwner = mpParent;
        sceVu0CopyVector(cylinder_ofs, pForm->mOfs);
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
        ckrad = pForm->mRad;
        mPos0[1] += 10.0f + pForm->mHeight1;
        Vu0CopyVectorMoveI(mPos1, mpPoint1);
        mPos1[1] += pForm->mHeight1;
        mLength = pForm->mHeight0 - pForm->mHeight1;
        mPos0_org[1] += mLength;
        gmin[0] = gmin[2] = -ckrad;
        gmin[1] = pForm->mHeight1;
        gmax[0] = gmax[2] = ckrad;
        gmax[1] = pForm->mHeight0;
        sceVu0AddVector(gmin, gmin, mPos0);
        sceVu0AddVector(gmax, gmax, mPos0);
        Adj_scr_grid_bit_get(mpManager, gmin, gmax, mpManager->mGrid0_size, mpManager->mGrid0_base, model_grid_bit);
        if (opt_flag & 1) {
            for (pModel_work = mpManager->mpModel_work; pModel_work; pModel_work = pModel_work->mpNext) {
                for (pPoly3 = pModel_work->mpPrim; pPoly3; ) {
                    pCkprim = pPoly3;
                    pPoly3 = pPoly3->mpNext;
                    attr = pCkprim->mFlag;
                    if (attr & gate_key) continue;
                    if (!(attr & 5)) continue;
                    if (!(pCkprim->mGrid0[0] & model_grid_bit[0])) continue;
                    if (!(pCkprim->mGrid0[2] & model_grid_bit[2])) continue;
                    if (!poly_far_check_1(pCkprim, mPos0, 5.0f + ckrad)) continue;
                    if (!height_check(pCkprim, mPos0, pForm->mHeight0, pForm->mHeight1)) continue;
                    if (!prim_touch_check(pCkprim, point, pForm)) continue;
                    attr = pCkprim->mFlag;
                    if (!(attr & 1)) {
                        if (attr & 4) {
                            is_flag = 4;
                        } else {
                            is_flag = 2;
                        }
                    } else {
                        is_flag = 1;
                    }
                    if (pCkprim->mFlag & 0x10) {
                        mpTouch = pCkprim->mpParent;
                        attr = 64;
                    } else {
                        attr = 0;
                    }
                    touch_bit = is_flag | attr | 0x80000000;
                    info |= touch_bit;
                    pForm->mInfo |= touch_bit;
                }
            }
        }
        if (opt_flag & 2) {
            sceVu0AddVector(pos0, mpPoint0, cylinder_ofs);
            pos0[1] += pForm->mHeight0;
            Vu0CopyVectorMoveI(pos1, pos0);
            pos1[1] += pForm->mHeight1;
            if (Adj_scr_floor_height_check_main(mpManager, pos0, pos1, point, norm)) {
                touch_bit = 0x80000002;
                info |= touch_bit;
                pForm->mInfo |= touch_bit;
            }
        }
    }
    return info;
}

#endif
