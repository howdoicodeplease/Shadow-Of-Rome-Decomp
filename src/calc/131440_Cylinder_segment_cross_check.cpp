// Recovered from calc.cpp: Cylinder_segment_cross_check at 0x131440, 764 bytes.
// segment vs upright cylinder test

// Recovered from calc.cpp: Cylinder_segment_cross_check at 0x131440, 764 bytes.
// Tests the segment pos0-pos1 against an upright cylinder placed by mat
// (size[0] radius, size[1] height). Both ends go into the cylinder's local
// space and are clipped to 0 <= y <= height; then, when the segment is long
// enough, the point on it nearest the axis decides, otherwise the two ends.

#ifndef RECOVERED_CYLINDER_SEGMENT_CROSS_CHECK_CPP
#define RECOVERED_CYLINDER_SEGMENT_CROSS_CHECK_CPP

#include "include/vu0.h"

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

extern "C" {
void sceVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);
void sceVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1);
void sceVu0InterVector(float *v0, float *v1, float *v2, float t);
void sceVu0SubVector(float *v0, float *v1, float *v2);
void sceVu0MulVector(float *v0, float *v1, float *v2);
void sceVu0ScaleVector(float *v0, float *v1, float t);
void sceVu0AddVector(float *v0, float *v1, float *v2);
}

static inline int Segment_axis_nearest(float *cpos, float *p0, float *p1, float *org)
{
    sceVu0FVECTOR wvec;
    sceVu0FVECTOR dvec;
    float len2;
    float t;

    sceVu0SubVector(dvec, p1, p0);
    sceVu0MulVector(wvec, dvec, dvec);
    len2 = wvec[0] + wvec[1] + wvec[2];
    if (len2 <= 0.01f) return 0;
    sceVu0SubVector(wvec, org, p0);
    sceVu0MulVector(wvec, wvec, dvec);
    t = wvec[0] + wvec[1] + wvec[2];
    if (t < 0.01f || len2 < t) return 0;
    t /= len2;
    sceVu0ScaleVector(cpos, dvec, t);
    sceVu0AddVector(cpos, cpos, p0);
    return 1;
}

int Cylinder_segment_cross_check(float (*mat)[4], float *size, float *pos0, float *pos1)
{
    sceVu0FVECTOR cpos;
    sceVu0FVECTOR tpos0;
    sceVu0FVECTOR tpos1;
    sceVu0FVECTOR tvec = { 0.0f, 0.0f, 0.0f, 1.0f };
    sceVu0FMATRIX invmat;

    sceVu0InversMatrix(invmat, mat);
    sceVu0ApplyMatrix(tpos0, invmat, pos0);
    sceVu0ApplyMatrix(tpos1, invmat, pos1);
    if (tpos0[1] > tpos1[1]) {
        sceVu0CopyVector(cpos, tpos0);
        sceVu0CopyVector(tpos0, tpos1);
        sceVu0CopyVector(tpos1, cpos);
    }
    if (tpos0[1] > size[1] || tpos1[1] < 0.0f) return 0;
    if (tpos0[1] < 0.0f) {
        sceVu0InterVector(tpos0, tpos1, tpos0, -tpos0[1] / (tpos1[1] - tpos0[1]));
    }
    if (tpos1[1] > size[1]) {
        sceVu0InterVector(tpos1, tpos1, tpos0, (size[1] - tpos0[1]) / (tpos1[1] - tpos0[1]));
    }
    if (Segment_axis_nearest(cpos, tpos0, tpos1, tvec)) {
        if (cpos[0] * cpos[0] + cpos[2] * cpos[2] < size[0] * size[0]) return 1;
    } else {
        if (tpos0[0] * tpos0[0] + tpos0[2] * tpos0[2] < size[0] * size[0]) return 1;
        if (tpos1[0] * tpos1[0] + tpos1[2] * tpos1[2] < size[0] * size[0]) return 1;
    }
    return 0;
}

#endif
