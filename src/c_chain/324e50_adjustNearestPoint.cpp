// Recovered from c_chain.cpp: adjustNearestPoint at 0x324e50, 1636 bytes.
// Fable clean C

#ifndef RECOVERED_ADJUSTNEARESTPOINT_CPP
#define RECOVERED_ADJUSTNEARESTPOINT_CPP

// classCHAIN::adjustNearestPoint at 0x324e50 (c_chain.cpp), clean C.
// Pulls the closest points of two lines (A1 + s La, B1 + t Lb) back onto
// the segments when s or t falls outside 0..1: the offending parameter is
// clamped and the other point is projected again onto its own segment.

#include "include/vu0.h"

class classCHAIN {
public:
    void adjustNearestPoint(float *A1, float *La, float *B1, float *Lb, float s, float t, float *SegA, float *SegB);
};

#define MIN_(x, hi) (((hi) > (x)) ? (x) : (hi))
#define CLAMP(x, lo, hi) (((lo) > MIN_(x, hi)) ? (lo) : MIN_(x, hi))

// Parameter of P projected onto the line A + t L; writes the foot to out.
static inline float calcPointLine(float *P, float *A, float *L, float *out)
{
    sceVu0FVECTOR v;
    float len;
    float t;

    len = sceVu0InnerProduct(L, L);
    if (len < 1e-6f)
        return 0.0f;
    sceVu0SubVector(v, P, A);
    t = sceVu0InnerProduct(L, v) / len;
    sceVu0ScaleVector(out, L, t);
    sceVu0AddVector(out, out, A);
    return t;
}

// P projected onto the segment A .. A + L; writes the clamped foot to out.
static inline void calcPointSegment(float *P, float *A, float *L, float *out)
{
    sceVu0FVECTOR v;
    float len;
    float t;

    len = sceVu0InnerProduct(L, L);
    if (len < 1e-6f)
        return;
    sceVu0SubVector(v, P, A);
    t = sceVu0InnerProduct(L, v) / len;
    t = CLAMP(t, 0.0f, 1.0f);
    sceVu0ScaleVector(out, L, t);
    sceVu0AddVector(out, out, A);
}

void classCHAIN::adjustNearestPoint(float *A1, float *La, float *B1, float *Lb, float s, float t, float *SegA, float *SegB)
{
    if ((s < 0.0f || s > 1.0f) && (t < 0.0f || t > 1.0f)) {
        s = CLAMP(s, 0.0f, 1.0f);
        sceVu0ScaleVector(SegA, La, s);
        sceVu0AddVector(SegA, SegA, A1);
        t = calcPointLine(SegA, B1, Lb, SegB);
        if (t < 0.0f || t > 1.0f) {
            t = CLAMP(t, 0.0f, 1.0f);
            sceVu0ScaleVector(SegB, Lb, t);
            sceVu0AddVector(SegB, SegB, B1);
            calcPointSegment(SegB, A1, La, SegA);
            calcPointSegment(SegA, B1, Lb, SegB);
        }
    } else if (s < 0.0f || s > 1.0f) {
        s = CLAMP(s, 0.0f, 1.0f);
        sceVu0ScaleVector(SegA, La, s);
        sceVu0AddVector(SegA, SegA, A1);
        calcPointSegment(SegA, B1, Lb, SegB);
    } else if (t < 0.0f || t > 1.0f) {
        t = CLAMP(t, 0.0f, 1.0f);
        sceVu0ScaleVector(SegB, Lb, t);
        sceVu0AddVector(SegB, SegB, B1);
        calcPointSegment(SegB, A1, La, SegA);
    }
}

#endif
