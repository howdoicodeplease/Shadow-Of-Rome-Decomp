// Recovered from c_adj_obj.cpp: Obj_floor_check at 0x16f720, 1308 bytes.
// Finds the highest object top under pos: box works (attribute bit 1) are
// tested in their own space, pulling the point in to the work's edge by rad
// (scaling it by 1 - rad/len) when it lies outside; cylinder works by radius. Writes the height to
// pHeight and returns whether any was found.

#ifndef RECOVERED_OBJ_FLOOR_CHECK_CPP
#define RECOVERED_OBJ_FLOOR_CHECK_CPP

#include "include/vu0.h"

static inline float Fabs(float x) { return (x < 0.0f) ? -x : x; }
extern "C" float sqrtf(float);

class classWORK_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
};

struct ADJ_OBJ_WORK {
    unsigned char mFlag;            // +0x0
    signed char mHit_flag;          // +0x1
    signed char mHit_flag_old;      // +0x2
    unsigned char _pad_3;
    float (*pMat)[4][4];            // +0x4
    short mHit_cnt;                 // +0x8
    unsigned char _pad_a[6];
    sceVu0FVECTOR mSize;            // +0x10
    sceVu0FVECTOR mSize_org;        // +0x20
    float mScale_x;                 // +0x30
    float mScale_y;                 // +0x34
    float mScale_z;                 // +0x38
    unsigned char _pad_3c[4];
    sceVu0FVECTOR mPos;             // +0x40
    sceVu0FVECTOR mOld;             // +0x50
    float mOffset[3];               // +0x60
    float mMat_flag;                // +0x6c
    unsigned char _pad_70[0x10];
    sceVu0FVECTOR mOffset_org;      // +0x80
    unsigned char _pad_90[0x10];
};

class classADJ_OBJ {
public:
    signed char mWork_num;          // +0x0
    signed char mEntry_num;         // +0x1
    unsigned char _pad_2[2];
    ADJ_OBJ_WORK *mpWork_adr;       // +0x4
    classWORK_CORE *mpParent;       // +0x8
    unsigned int mAttr;             // +0xc
};

class classOBJ_MODEL {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char _pad_1[0x27f];
    classADJ_OBJ mAdj;              // +0x280
};

class WORK_MAN_LIST {
public:
    WORK_MAN_LIST *mpNext;          // +0x0
    classOBJ_MODEL *mpWork;         // +0x4
};

class classWORK_MAN {
public:
    unsigned char _pad_0[0x20];
    WORK_MAN_LIST *mpList;          // +0x20
};

extern classWORK_MAN DAT_004e69e0;
extern "C" void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
extern "C" void sceVu0TransMatrix(float (*m0)[4], float (*m1)[4], float *tv);
extern "C" void sceVu0InversMatrix(float (*m0)[4], float (*m1)[4]);
extern "C" void sceVu0AddVector(float *v0, float *v1, float *v2);
void Vu0_make_matrix_Y(float (*m)[4], short ang);

int Obj_floor_check(classWORK_CORE * pMain_work, float * pHeight, float * pos, float rad)
{
    WORK_MAN_LIST * pList;
    classADJ_OBJ * pAdj_om;
    classOBJ_MODEL * pOm;
    sceVu0FVECTOR dpos;
    sceVu0FVECTOR hpos;
    sceVu0FMATRIX mat;
    sceVu0FMATRIX invmat;
    ADJ_OBJ_WORK * pAdj_wk;
    int i;
    int flag;
    int flag2;
    float yy;
    float hh;
    float dis0;

    yy = -3.4028235e38f;
    flag = 0;
    dpos[3] = hpos[3] = 1.0f;
    for (pList = DAT_004e69e0.mpList; pList != 0; pList = pList->mpNext) {
        pOm = pList->mpWork;
        pAdj_om = &pOm->mAdj;
        if ((classWORK_CORE *)pOm == pMain_work) continue;
        if (!pOm->mBe_flag) continue;
        if (!pAdj_om->mEntry_num) continue;
        if ((pAdj_wk = pAdj_om->mpWork_adr) == 0) continue;
        if (pAdj_om->mAttr & 0x41) continue;
        if (pAdj_om->mAttr & 2) {
            for (i = 0; i < pAdj_om->mEntry_num; i++, pAdj_wk++) {
                if (!pAdj_wk->mFlag) continue;
                if (pAdj_wk->pMat == 0) {
                    Vu0_make_matrix_Y(mat, pAdj_om->mpParent->mDir_y);
                    sceVu0TransMatrix(mat, mat, pAdj_om->mpParent->mPos);
                } else {
                    pAdj_wk->mMat_flag = 1.0f;
                    sceVu0TransMatrix(mat, *pAdj_wk->pMat, pAdj_wk->mOffset_org);
                }
                sceVu0InversMatrix(invmat, mat);
                sceVu0ApplyMatrix(hpos, invmat, pos);
                if (pAdj_wk->mSize[1] < hpos[1]) {
                    flag2 = 0;
                    if (Fabs(hpos[0]) <= pAdj_wk->mSize[0] && Fabs(hpos[2]) <= pAdj_wk->mSize[2]) {
                        flag2 = 1;
                    } else {
                        dis0 = rad / sqrtf(hpos[0] * hpos[0] + hpos[2] * hpos[2]);
                        {
                            double d = dis0;
                            d = 1.0 - d;
                            hpos[0] *= (float)d;
                            hpos[2] *= (float)d;
                        }
                        if (Fabs(hpos[0]) <= pAdj_wk->mSize[0] && Fabs(hpos[2]) <= pAdj_wk->mSize[2]) {
                            flag2 = 1;
                        }
                    }
                    if (flag2) {
                        if (pAdj_wk->pMat == 0) {
                            sceVu0FMATRIX m;
                            sceVu0FVECTOR vec;
                            Vu0_make_matrix_Y(m, pAdj_om->mpParent->mDir_y);
                            sceVu0ApplyMatrix(vec, m, pAdj_wk->mOffset_org);
                            sceVu0AddVector(dpos, vec, pAdj_om->mpParent->mPos);
                            dpos[3] = 1.0f;
                        } else {
                            pAdj_wk->mMat_flag = 1.0f;
                            sceVu0ApplyMatrix(dpos, *pAdj_wk->pMat, pAdj_wk->mOffset_org);
                            if ((pAdj_om->mAttr & 0x200) && pAdj_om->mpParent) {
                                pAdj_wk->mPos[1] = pAdj_om->mpParent->mPos[1];
                            }
                        }
                        hh = dpos[1] + pAdj_wk->mSize[1];
                        if (hh > yy) {
                            yy = hh;
                            flag = 1;
                        }
                    }
                }
            }
        } else {
            for (i = 0; i < pAdj_om->mEntry_num; i++, pAdj_wk++) {
                if (!pAdj_wk->mFlag) continue;
                if (pAdj_wk->pMat == 0) {
                    sceVu0FMATRIX m;
                    sceVu0FVECTOR vec;
                    Vu0_make_matrix_Y(m, pAdj_om->mpParent->mDir_y);
                    sceVu0ApplyMatrix(vec, m, pAdj_wk->mOffset_org);
                    sceVu0AddVector(dpos, vec, pAdj_om->mpParent->mPos);
                    dpos[3] = 1.0f;
                } else {
                    pAdj_wk->mMat_flag = 1.0f;
                    sceVu0ApplyMatrix(dpos, *pAdj_wk->pMat, pAdj_wk->mOffset_org);
                    if ((pAdj_om->mAttr & 0x200) && pAdj_om->mpParent) {
                        pAdj_wk->mPos[1] = pAdj_om->mpParent->mPos[1];
                    }
                }
                hh = dpos[1] + pAdj_wk->mSize[1];
                if (hh < pos[1]) {
                    if ((dpos[0] - pos[0]) * (dpos[0] - pos[0]) + (dpos[2] - pos[2]) * (dpos[2] - pos[2])
                        < pAdj_wk->mSize[0] * pAdj_wk->mSize[0]) {
                        if (hh > yy) {
                            yy = hh;
                            flag = 1;
                        }
                    }
                }
            }
        }
    }
    if (flag && pHeight) {
        *pHeight = yy;
    }
    return flag;
}

#endif
