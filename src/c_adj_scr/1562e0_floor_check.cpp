// Recovered from c_adj_scr.cpp: floor_check at 0x1562e0, 2148 bytes.
// classADJ_SCR_CYLINDER::floor_check (asm-only list)

#ifndef RECOVERED_FLOOR_CHECK_CPP
#define RECOVERED_FLOOR_CHECK_CPP

// classADJ_SCR_CYLINDER::floor_check at 0x1562e0, 2148 bytes.

#include "include/vu0.h"

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[0xc];
    unsigned int mCheck_cnt;           // +0x0c
    unsigned int mGrid0[3];            // +0x10
    unsigned int mGrid1[3];            // +0x1c
    unsigned int mFlag;                // +0x28
    void *mpParent;                    // +0x2c
    sceVu0FVECTOR mNormal;             // +0x30
    sceVu0FVECTOR mVertex[3];          // +0x40
};

struct ADJ_SCR_GRID_INDEX {
    unsigned short *pList;             // +0x00
    int pad04;
    int start;                         // +0x08
    int num;                           // +0x0c
    int pad10[2];
};

struct ADJ_SCR_MODEL_WORK {
    unsigned char _pad_0[8];
    ADJ_SCR_PRIM_POLY3 *mpPrim;        // +0x08
    ADJ_SCR_GRID_INDEX *mpIdx;         // +0x0c
    unsigned char _pad_10[8];
    ADJ_SCR_MODEL_WORK *mpNext;        // +0x18
};

struct ADJ_SCR_FORM_WORK {
    signed char mActive;               // +0x00
    unsigned char _pad_1;
    unsigned char mAttr;               // +0x02
    unsigned char _pad_3[0xd];
    float mRad;                        // +0x10
    float mHeight0;                    // +0x14
    float mHeight1;                    // +0x18
    unsigned int mInfo;                // +0x1c
    unsigned char _pad_20[0x20];
    sceVu0FVECTOR mOfs;                // +0x40
};

class classADJ_SCR_MAN {
public:
    float mOrigin[4];                  // +0x00
    unsigned char _pad_10[0x10];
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
    unsigned char _pad_20[0x10];
    sceVu0FVECTOR mPos0;               // +0x30
    int floor_check(float *pHeight, float *floor_norm);
};

extern float DAT_004232f0[];
extern sceVu0FVECTOR DAT_004e6880[8];
extern sceVu0FVECTOR DAT_004e6900[8];
extern unsigned char adj_scr_next_vtx[3] __attribute__((section(".sdata")));

void Vu0_make_matrix_Y(float (*m)[4], short ang);
void Adj_scr_grid_bit_get(classADJ_SCR_MAN *pMan, float *min, float *max, int size, float *base, unsigned int *bit);
int poly_far_check_1(ADJ_SCR_PRIM_POLY3 *pPrim, float *pos, float rad);
int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *pMan, float *pos0, float *pos1, float (*pIs_pos)[4], float (*pIs_normal)[4]);
int Adj_scr_man_check_cnt_get(classADJ_SCR_MAN *);
void Adj_scr_man_check_cnt_add(classADJ_SCR_MAN *, int);

static inline float tsin(short a) { return DAT_004232f0[a & 0xfff]; }
static inline float tcos(short a) { return DAT_004232f0[(a + 1024) & 0xfff]; }

static inline float plane_dist(ADJ_SCR_PRIM_POLY3 *pPrim, float *pos)
{
    sceVu0FVECTOR tmp;
    float d;
    sceVu0MulVector(tmp, pPrim->mNormal, pPrim->mVertex[0]);
    d = -(tmp[0] + tmp[1] + tmp[2]);
    sceVu0MulVector(tmp, pPrim->mNormal, pos);
    return d + (tmp[0] + tmp[1] + tmp[2]);
}

static inline int poly_cross(ADJ_SCR_PRIM_POLY3 *pPrim, float *pos0, float *pos1, float *out)
{
    float d0 = plane_dist(pPrim, pos0);
    float d1 = plane_dist(pPrim, pos1);
    if (d0 * d1 < 0.0f) {
        d0 = (d0 < 0.0f) ? -d0 : d0;
        d1 = (d1 < 0.0f) ? -d1 : d1;
        sceVu0InterVector(out, pos0, pos1, d1 / (d0 + d1));
        return 1;
    }
    return 0;
}

static inline int poly_inside(float (*vtx)[4], float *normal, float *pos)
{
    sceVu0FVECTOR c;
    sceVu0FVECTOR f;
    sceVu0FVECTOR e;
    unsigned int k;
    k = 0;
    while (k < 3) {
        sceVu0SubVector(e, vtx[adj_scr_next_vtx[k]], vtx[k]);
        sceVu0SubVector(f, pos, vtx[k]);
        sceVu0OuterProduct(c, e, f);
        sceVu0Normalize(c, c);
        if (sceVu0InnerProduct(c, normal) < 0.0f) {
            return 0;
        }
        k++;
    }
    return 1;
}

static inline int floor_height(classADJ_SCR_MAN *pMan, float *pos, float *ispos, float *norm)
{
    sceVu0FVECTOR tpos;
    Vu0CopyVectorMove(tpos, pos);
    tpos[1] = pMan->mOrigin[1] - 1.0f;
    return Adj_scr_floor_height_check_main(pMan, pos, tpos, (float (*)[4])ispos, (float (*)[4])norm);
}

int classADJ_SCR_CYLINDER::floor_check(float *pHeight, float *floor_norm)
{
    ADJ_SCR_MODEL_WORK *pModel_work;
    ADJ_SCR_PRIM_POLY3 *pCkprim;
    ADJ_SCR_PRIM_POLY3 *pPoly3;
    sceVu0FVECTOR hnorm;
    sceVu0FVECTOR ispos;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR cylinder_ofs;
    unsigned int model_grid_bit[3];
    ADJ_SCR_GRID_INDEX *pIdx;
    float max_point;
    int x0;
    int z0;
    int i;
    int check_cnt;
    int div_num;
    int ang;
    unsigned int gate_key;
    unsigned short *pList;
    int is_flag;
    int work_loop;
    ADJ_SCR_FORM_WORK *pForm;
    sceVu0FVECTOR gmin;
    sceVu0FVECTOR gmax;
    ADJ_SCR_OWNER *pOwner;

    is_flag = 0;
    if (!mpManager) return 0;
    if (!mpManager->model_valid_check()) return 0;
    pForm = mpForm_work;
    max_point = -3.4028235e38f;
    for (work_loop = 0; work_loop < mForm_entry_num; work_loop++, pForm++) {
        if (!pForm->mActive) continue;
        if (pForm->mAttr & 1) continue;
        pOwner = mpParent;
        sceVu0CopyVector(cylinder_ofs, pForm->mOfs);
        {
            if (pOwner) switch (pOwner->mType) {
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
        sceVu0AddVector(pos0, mpPoint0, cylinder_ofs);
        pos0[1] += pForm->mHeight0;
        sceVu0AddVector(pos1, mpPoint0, cylinder_ofs);
        pos1[1] -= 150.0f;
        if (floor_height(mpManager, pos0, ispos, floor_norm)) {
            is_flag = 1;
            if (max_point < ispos[1]) {
                max_point = ispos[1];
            }
        }
    }
    if (is_flag) {
        *pHeight = max_point;
        return 2;
    }

    pForm = mpForm_work;
    for (work_loop = 0; work_loop < mForm_entry_num; work_loop++, pForm++) {
        if (!pForm->mActive) continue;
        if (pForm->mAttr & 1) continue;
        sceVu0AddVector(mPos0, mpPoint0, cylinder_ofs);
        for (ang = 0, i = 0; i < 8; i++, ang = (ang + 512) & 0xfff) {
            DAT_004e6880[i][0] = pForm->mRad * tcos(ang);
            DAT_004e6880[i][1] = pForm->mHeight0;
            DAT_004e6880[i][2] = pForm->mRad * tsin(ang);
            sceVu0AddVector(DAT_004e6880[i], DAT_004e6880[i], mPos0);
            Vu0CopyVectorMoveI(DAT_004e6900[i], DAT_004e6880[i]);
            DAT_004e6900[i][1] = mpManager->mOrigin[1] - 1.0f;
        }
        gate_key = ((classADJ_SCR *)this)->gate_key_calc();
        model_grid_bit[0] = 0;
        model_grid_bit[1] = 0;
        model_grid_bit[2] = 0;
        gmin[0] = gmin[2] = -pForm->mRad;
        gmin[1] = pForm->mHeight1;
        gmax[0] = gmax[2] = pForm->mRad;
        gmax[1] = pForm->mHeight0;
        sceVu0AddVector(gmin, gmin, mPos0);
        sceVu0AddVector(gmax, gmax, mPos0);
        Adj_scr_grid_bit_get(mpManager, gmin, gmax, mpManager->mGrid0_size, mpManager->mGrid0_base, model_grid_bit);
        max_point = -3.4028235e38f;
        for (pModel_work = mpManager->mpModel_work; pModel_work; pModel_work = pModel_work->mpNext) {
            pPoly3 = pModel_work->mpPrim;
            div_num = mpManager->mGrid0_size;
            check_cnt = Adj_scr_man_check_cnt_get(mpManager);
            for (z0 = 0; z0 < div_num; z0++) {
                for (x0 = 0; x0 < div_num; x0++) {
                    if (!(model_grid_bit[0] & (1 << x0))) continue;
                    if (!(model_grid_bit[2] & (1 << z0))) continue;
                    if (!pModel_work->mpIdx) continue;
                    pIdx = pModel_work->mpIdx + z0 * div_num + x0;
                    pList = pIdx->pList + pIdx->start;
                    for (i = 0; i < pIdx->num; i++, pList++) {
                        pCkprim = &pPoly3[*pList];
                        if (!(pCkprim->mCheck_cnt < check_cnt)) continue;
                        if (pCkprim->mFlag & 0x80) continue;
                        if (pCkprim->mFlag & gate_key) continue;
                        if (!poly_far_check_1(pCkprim, mPos0, 5.0f + pForm->mRad)) continue;
                        for (ang = 0; ang < 8; ang++) {
                            if (!poly_cross(pCkprim, DAT_004e6880[ang], DAT_004e6900[ang], ispos)) continue;
                            if (!poly_inside(pCkprim->mVertex, pCkprim->mNormal, ispos)) continue;
                            if (ispos[1] > max_point) {
                                max_point = ispos[1];
                                Vu0CopyVectorMoveI(hnorm, pCkprim->mNormal);
                            }
                            is_flag = 16;
                        }
                    }
                }
            }
        }
        if (is_flag) {
            *pHeight = max_point;
            Vu0CopyVectorMoveI(floor_norm, hnorm);
        }
    }
    Adj_scr_man_check_cnt_add(mpManager, 1);
    return is_flag;
}

#endif
