// Recovered from c_chain.cpp: intersect at 0x324a00, 1096 bytes.
// closest points between two segments

#ifndef RECOVERED_INTERSECT_CPP
#define RECOVERED_INTERSECT_CPP

// Recovered from c_chain.cpp: classCHAIN::intersect at 0x324a00, 1096 bytes.
// Closest points between segment (or line, when inf) A1-A2 and B1-B2,
// written to SegA and SegB. A degenerate segment projects its point onto
// the other one; near-parallel pairs go to calcParallelLine; otherwise the
// usual 2x2 solve, with points off either segment handed to
// adjustNearestPoint.

#ifndef RECOVERED_CHAIN_INTERSECT_CPP
#define RECOVERED_CHAIN_INTERSECT_CPP

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));

extern "C" {
void sceVu0SubVector(float *v0, float *v1, float *v2);
float sceVu0InnerProduct(float *v0, float *v1);
void sceVu0ScaleVector(float *v0, float *v1, float t);
void sceVu0AddVector(float *v0, float *v1, float *v2);
}

#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

class classCHAIN {
public:
    void intersect(float *A1, float *A2, float *B1, float *B2, bool inf, float *SegA, float *SegB);
    void calcParallelLine(float *A1, float *A2, float *La, float *B1, float *B2, float *Lb, bool inf, float *SegA, float *SegB);
    void adjustNearestPoint(float *A1, float *La, float *B1, float *Lb, float t, float s, float *SegA, float *SegB);
};

static inline void Point_line_nearest(float *Seg, float *P, float *L0, float *L, bool inf)
{
    sceVu0FVECTOR AB;
    float len;
    float t;

    len = sceVu0InnerProduct(L, L);
    if (len < 1e-6f) return;
    sceVu0SubVector(AB, P, L0);
    t = sceVu0InnerProduct(L, AB) / len;
    if (!inf) t = MAX(0.0f, MIN(1.0f, t));
    sceVu0ScaleVector(Seg, L, t);
    sceVu0AddVector(Seg, Seg, L0);
}

void classCHAIN::intersect(float *A1, float *A2, float *B1, float *B2, bool inf, float *SegA, float *SegB)
{
    sceVu0FVECTOR La;
    sceVu0FVECTOR Lb;
    float L11;
    float L22;
    sceVu0FVECTOR AB;
float L12;
    float DetL;
    float ra;
    float rb;
    float s;
    float t;

    sceVu0SubVector(La, A2, A1);
    sceVu0SubVector(Lb, B2, B1);
    L11 = sceVu0InnerProduct(La, La);
    L22 = sceVu0InnerProduct(Lb, Lb);
    if (L11 < 1e-12f) {
        Point_line_nearest(SegB, A1, B1, Lb, inf);
    } else if (L22 < 1e-12f) {
        Point_line_nearest(SegA, B1, A1, La, inf);
    } else {
        sceVu0SubVector(AB, B1, A1);
        L12 = -sceVu0InnerProduct(La, Lb);
        DetL = L11 * L22 - L12 * L12;
        if ((DetL < 0.0f ? -DetL : DetL) < 1e-6f) {
            calcParallelLine(A1, A2, La, B1, B2, Lb, inf, SegA, SegB);
            return;
        }
        ra = sceVu0InnerProduct(La, AB);
        rb = -sceVu0InnerProduct(Lb, AB);
        s = (L11 * rb - ra * L12) / DetL;
        t = (L22 * ra - rb * L12) / DetL;
        sceVu0ScaleVector(SegA, La, t);
        sceVu0ScaleVector(SegB, Lb, s);
        sceVu0AddVector(SegA, SegA, A1);
        sceVu0AddVector(SegB, SegB, B1);
        if (inf == false) {
            if (t < 0.0f || t > 1.0f || s < 0.0f || s > 1.0f) {
                adjustNearestPoint(A1, La, B1, Lb, t, s, SegA, SegB);
            }
        }
    }
}

#endif

#endif
