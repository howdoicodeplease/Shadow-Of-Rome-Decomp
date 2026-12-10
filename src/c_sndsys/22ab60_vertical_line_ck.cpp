// Recovered from c_sndsys.cpp: vertical_line_ck at 0x22ab60, 392 bytes.

// Recovered from c_sndsys.cpp: classSNDSYS::vertical_line_ck at 0x22ab60, 392 bytes.
// Finds the foot of the perpendicular from p3 onto the line p2-p1 and stores
// it in vp, clamped to the segment: if the foot lies beyond p2 or p1, vp is
// set to that end point.

#ifndef RECOVERED_VERTICAL_LINE_CK_CPP
#define RECOVERED_VERTICAL_LINE_CK_CPP

#include "include/vu0.h"

class classSNDSYS {
public:
    void vertical_line_ck(float *vp, float *p1, float *p2, float *p3);
};

float Vu0_vector_length(float *v);

void classSNDSYS::vertical_line_ck(float *vp, float *p1, float *p2, float *p3)
{
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    float len0;
    float len1;

    sceVu0SubVector(v0, p1, p2);
    sceVu0SubVector(v1, p3, p2);
    len0 = Vu0_vector_length(v0);
    len1 = Vu0_vector_length(v1);
    sceVu0Normalize(v0, v0);
    sceVu0Normalize(v1, v1);
    len1 = len1 * (v0[0] * v1[0] + v0[1] * v1[1] + v0[2] * v1[2]);
    sceVu0ScaleVector(vp, v0, len1);
    sceVu0AddVector(vp, vp, p2);
    sceVu0SubVector(v0, p1, p2);
    sceVu0SubVector(v1, p3, p2);
    if (sceVu0InnerProduct(v0, v1) < 0.0f) {
        sceVu0CopyVector(vp, p2);
        return;
    }
    sceVu0SubVector(v0, p2, p1);
    sceVu0SubVector(v1, p3, p1);
    if (sceVu0InnerProduct(v0, v1) < 0.0f) {
        sceVu0CopyVector(vp, p1);
        return;
    }
    sceVu0CopyVector(vp, vp);
}

#endif
