// Recovered from c_adj_scr.cpp: line_touch_check at 0x153120, 596 bytes.
// line_touch_check: inline plane/edge tests

// Recovered from c_adj_scr.cpp: line_touch_check at 0x153120, 596 bytes.
// Checks whether the segment pos0-pos1 passes through triangle pPoly3.
// The ends must lie on opposite sides of the triangle's plane; the crossing
// point is then tested against each edge (the edge normal must not point
// away from the face normal). On a hit the point is copied to is_pos.
//
// Matching notes: the edge test's work vectors live in the caller so they
// sit above the plane test's on the stack. The vertex addresses are
// written as byte offset + base, which puts the index first in the addu.
// The plane offsets use their own locals (pd, pd1) and the abs values are
// ternaries.

#ifndef RECOVERED_LINE_TOUCH_CHECK_CPP
#define RECOVERED_LINE_TOUCH_CHECK_CPP

#include "include/vu0.h"

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mNormal;          // +0x30
    sceVu0FVECTOR mVertex[3];       // +0x40
};

extern unsigned char DAT_004b0ac8[] __attribute__((section(".sdata")));

void sceVu0MulVector(float *v0, float *v1, float *v2);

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

int line_touch_check(ADJ_SCR_PRIM_POLY3 *pPoly3, float *pos0, float *pos1, float *is_pos)
{
    sceVu0FVECTOR point;
    sceVu0FVECTOR cross;
    sceVu0FVECTOR to_point;
    sceVu0FVECTOR edge;

    if (line_cross_point(pPoly3, pos0, pos1, point)) {
        if (point_in_poly3(pPoly3, point, edge, to_point, cross)) {
            sceVu0CopyVector(is_pos, point);
            return 1;
        }
    }
    return 0;
}

#endif
