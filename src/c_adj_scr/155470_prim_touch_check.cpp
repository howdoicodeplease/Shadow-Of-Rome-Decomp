// Recovered from c_adj_scr.cpp: prim_touch_check at 0x155470, 3652 bytes.
// big10 clean C

#ifndef RECOVERED_PRIM_TOUCH_CHECK_CPP
#define RECOVERED_PRIM_TOUCH_CHECK_CPP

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

class classADJ_SCR_MAN;
struct ADJ_SCR_OWNER;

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
    int prim_touch_check(ADJ_SCR_PRIM_POLY3 *pPoly3, float *point, ADJ_SCR_FORM_WORK *pForm);
};

extern unsigned char DAT_004b0ac8[] __attribute__((section(".sdata")));

void sceVu0MulVector(float *v0, float *v1, float *v2);
int Calc_point_for_segment(float *is_point, float *vert1, float *vert2, float *point);
float Vu0_distance(float *vec0, float *vec1);

static inline int line_cross_point(ADJ_SCR_PRIM_POLY3 *pPoly3, float *pos0, float *pos1, float *point)
{
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    float d0;
    float d1;
    float pd;
    float pd1;

    sceVu0MulVector(v0, pPoly3->mNormal, pPoly3->mVertex[0]);
    pd = -(v0[0] + v0[1] + v0[2]);
    sceVu0MulVector(v0, pPoly3->mNormal, pos0);
    d0 = pd + (v0[0] + v0[1] + v0[2]);
    sceVu0MulVector(v1, pPoly3->mNormal, pPoly3->mVertex[0]);
    pd1 = -(v1[0] + v1[1] + v1[2]);
    sceVu0MulVector(v1, pPoly3->mNormal, pos1);
    d1 = pd1 + (v1[0] + v1[1] + v1[2]);
    if (d0 * d1 < 0.0f) {
        d0 = (d0 < 0.0f) ? -d0 : d0;
        d1 = (d1 < 0.0f) ? -d1 : d1;
        sceVu0InterVector(point, pos0, pos1, d1 / (d0 + d1));
        return 1;
    }
    return 0;
}

static inline int point_in_poly3(ADJ_SCR_PRIM_POLY3 *pPoly3, float *point, float *edge, float *to_point, float *cross)
{
    unsigned int i;

    for (i = 0; i < 3; i++) {
        sceVu0SubVector(edge, (float *)(DAT_004b0ac8[i] * 16 + (char *)pPoly3->mVertex), (float *)(i * 16 + (char *)pPoly3->mVertex));
        sceVu0SubVector(to_point, point, (float *)(i * 16 + (char *)pPoly3->mVertex));
        sceVu0OuterProduct(cross, edge, to_point);
        sceVu0Normalize(cross, cross);
        if (sceVu0InnerProduct(cross, pPoly3->mNormal) < 0.0f) {
            return 0;
        }
    }
    return 1;
}

static inline float surface_distance(ADJ_SCR_PRIM_POLY3 *pPoly3, float *pos)
{
    sceVu0FVECTOR v;
    float pd;

    sceVu0MulVector(v, pPoly3->mNormal, pPoly3->mVertex[0]);
    pd = -(v[0] + v[1] + v[2]);
    sceVu0MulVector(v, pPoly3->mNormal, pos);
    return pd + (v[0] + v[1] + v[2]);
}

#define DIST_XZ(a, b) sqrtf(((a)[0] - (b)[0]) * ((a)[0] - (b)[0]) + ((a)[2] - (b)[2]) * ((a)[2] - (b)[2]))

extern "C" float sqrtf(float);

int classADJ_SCR_CYLINDER::prim_touch_check(ADJ_SCR_PRIM_POLY3 *pPoly3, float *point, ADJ_SCR_FORM_WORK *pForm)
{
    sceVu0FVECTOR near_point;
    sceVu0FVECTOR is_point;
    sceVu0FVECTOR surface_vec;
    sceVu0FVECTOR vec0;
    sceVu0FVECTOR vec1;
    sceVu0FVECTOR vec2;
    sceVu0FVECTOR vec3;
    float rad;
    float top;
    float bottom;
    float surface_dis;
    float dis0;
    float dis1;
    float near_dis;
    int is_flag;
    int i;

    is_flag = 0;
    rad = 0.005f + pForm->mRad;
    bottom = mPos0[1] - 0.005f;
    top = 0.005f + mPos0_org[1];
    if (bottom >= pPoly3->mVertex[0][1] && bottom >= pPoly3->mVertex[1][1] && bottom >= pPoly3->mVertex[2][1]) return 0;
    if (top < pPoly3->mVertex[0][1] && top < pPoly3->mVertex[1][1] && top < pPoly3->mVertex[2][1]) return 0;
    if (pPoly3->mFlag & 4) {
        sceVu0FVECTOR cross;
        sceVu0FVECTOR to_point;
        sceVu0FVECTOR edge;
        if (line_cross_point(pPoly3, mPos0, mPos0_org, is_point) && point_in_poly3(pPoly3, is_point, edge, to_point, cross)) {
            sceVu0CopyVector(point, is_point);
            return 1;
        }
        return 0;
    }
    surface_dis = surface_distance(pPoly3, mPos0);
    {
        sceVu0FVECTOR nvec;
        if (surface_dis > 0.0f) {
            sceVu0ScaleVectorXYZ(nvec, pPoly3->mNormal, -1.0f);
        } else {
            sceVu0CopyVectorXYZ(nvec, pPoly3->mNormal);
        }
        nvec[3] = 1.0f;
        sceVu0ScaleVectorXYZ(nvec, nvec, (surface_dis < 0.0f) ? -surface_dis : surface_dis);
        sceVu0AddVector(is_point, nvec, mPos0);
    }
    sceVu0SubVector(surface_vec, is_point, mPos0);
    surface_vec[1] = 0.0f;
    sceVu0Normalize(surface_vec, surface_vec);
    sceVu0ScaleVector(surface_vec, surface_vec, rad);
    near_dis = 3.4028235e38f;
    dis0 = surface_dis;
    sceVu0AddVector(vec0, surface_vec, mPos0);
    {
        sceVu0FVECTOR cross;
        sceVu0FVECTOR to_point;
        sceVu0FVECTOR edge;
        if (line_cross_point(pPoly3, vec0, mPos0, is_point) && point_in_poly3(pPoly3, is_point, edge, to_point, cross)) {
            near_dis = DIST_XZ(mPos0, is_point);
            sceVu0CopyVector(near_point, is_point);
            is_flag = 1;
        }
    }
    sceVu0AddVector(vec0, surface_vec, mPos0_org);
    {
        sceVu0FVECTOR cross;
        sceVu0FVECTOR to_point;
        sceVu0FVECTOR edge;
        if (line_cross_point(pPoly3, vec0, mPos0_org, is_point) && point_in_poly3(pPoly3, is_point, edge, to_point, cross)) {
            dis1 = DIST_XZ(mPos0_org, is_point);
            if (near_dis > dis1) {
                sceVu0CopyVector(near_point, is_point);
                is_flag = 1;
            }
        }
    }
    if (is_flag) {
        sceVu0CopyVector(point, near_point);
        return is_flag;
    }
    for (i = 0; i < 3; i++) {
        if (pPoly3->mVertex[i][1] <= pPoly3->mVertex[DAT_004b0ac8[i]][1]) {
            Vu0CopyVectorMove(vec0, pPoly3->mVertex[i]);
            Vu0CopyVectorMove(vec1, pPoly3->mVertex[DAT_004b0ac8[i]]);
        } else {
            Vu0CopyVectorMove(vec1, pPoly3->mVertex[i]);
            Vu0CopyVectorMove(vec0, pPoly3->mVertex[DAT_004b0ac8[i]]);
        }
        if (vec0[1] <= top && vec1[1] >= bottom) {
            dis0 = vec1[1] - vec0[1];
            Vu0CopyVectorMove(vec2, vec0);
            Vu0CopyVectorMove(vec3, vec1);
            if (dis0 > 0.0f) {
                if (vec0[1] < bottom) {
                    sceVu0InterVector(vec2, vec1, vec0, (bottom - vec0[1]) / dis0);
                }
                if (vec1[1] > top) {
                    sceVu0InterVector(vec3, vec0, vec1, (vec1[1] - top) / dis0);
                }
            }
            if (Calc_point_for_segment(is_point, vec2, vec3, mPos0)) {
                if (top >= is_point[1] && is_point[1] > bottom) {
                    dis1 = DIST_XZ(mPos0, is_point);
                    if (dis1 <= rad && dis1 < near_dis) {
                        near_dis = dis1;
                        Vu0CopyVectorMove(near_point, is_point);
                        is_flag = 1;
                    }
                }
            } else {
                if (top >= vec2[1] && vec2[1] > bottom) {
                    dis1 = DIST_XZ(mPos0, vec2);
                    if (dis1 <= rad && dis1 < near_dis) {
                        near_dis = dis1;
                        Vu0CopyVectorMove(near_point, vec2);
                        is_flag = 1;
                    }
                }
                if (top >= vec3[1] && vec3[1] > bottom) {
                    dis1 = DIST_XZ(mPos0, vec3);
                    if (dis1 <= rad && dis1 < near_dis) {
                        near_dis = dis1;
                        Vu0CopyVectorMove(near_point, vec3);
                        is_flag = 1;
                    }
                }
            }
        }
    }
    if (is_flag) {
        sceVu0CopyVector(point, near_point);
        return is_flag;
    }
    surface_dis = Vu0_distance(mPos0, mPos1);
    {
        sceVu0FVECTOR cross;
        sceVu0FVECTOR to_point;
        sceVu0FVECTOR edge;
        if (line_cross_point(pPoly3, mPos0, mPos1, is_point) && point_in_poly3(pPoly3, is_point, edge, to_point, cross)) {
            is_flag = 1;
            sceVu0CopyVector(point, is_point);
        }
    }
    return is_flag;
}

#endif
