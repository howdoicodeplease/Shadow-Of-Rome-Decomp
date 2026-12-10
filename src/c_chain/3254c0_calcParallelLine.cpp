// Recovered from c_chain.cpp: calcParallelLine at 0x3254c0, 800 bytes.
// small clean C

// classCHAIN::calcParallelLine  0x3254c0  (800 bytes)
// Closest points of a line A (point A1, direction La) and a segment B1-B2:
// projects B1 onto line A into SegA; unless `infinite`, projects B2 too,
// gives up when both projections fall off the same end, clamps both line
// parameters to [0, 1] and puts SegA at their midpoint. SegB is SegA
// projected back onto line B (point B1, direction Lb). A2 is unused.

#ifndef RECOVERED_CALCPARALLELLINE_CPP
#define RECOVERED_CALCPARALLELLINE_CPP

#include "include/vu0.h"

class classCHAIN {
public:
    void calcParallelLine(float *A1, float *A2, float *La, float *B1, float *B2, float *Lb, bool infinite, float *SegA, float *SegB);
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

void classCHAIN::calcParallelLine(float *A1, float *A2, float *La, float *B1, float *B2, float *Lb, bool infinite, float *SegA, float *SegB)
{
    sceVu0FVECTOR tp;
    float t1;
    float t2;

    t1 = calcPointLine(B1, A1, La, SegA);
    if (infinite == 1)
        return;
    {
        float *pTp = tp;
        t2 = calcPointLine(B2, A1, La, pTp);
    }
    if (t1 < 0.0f && t2 < 0.0f)
        return;
    if (t1 > 1.0f && t2 > 1.0f)
        return;
    t2 = CLAMP(t2, 0.0f, 1.0f);
    t1 = CLAMP(t1, 0.0f, 1.0f);
    sceVu0ScaleVector(SegA, La, 0.5f * (t1 + t2));
    sceVu0AddVector(SegA, SegA, A1);
    calcPointLine(SegA, B1, Lb, SegB);
}

#endif
