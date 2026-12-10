// Recovered from c_camera_ctrl.cpp: Get_param at 0x2683d0, 540 bytes.

#ifndef RECOVERED_GET_PARAM_CPP
#define RECOVERED_GET_PARAM_CPP

// Recovered from c_camera_ctrl.cpp: Get_param at 0x2683d0, 540 bytes.
// Where a position lies between two neighbouring camera edges, as a ratio:
// each edge's normal (its direction turned a quarter turn, towards the side
// of the other edge's centre) gives the position's distance from that edge,
// and the result is the back distance over the sum of both.

#include "include/vu0.h"

struct CAMERA_AT_EDGE {
    sceVu0FVECTOR mP0;              // +0x0
    sceVu0FVECTOR mP1;              // +0x10
    unsigned char _pad_20[0x10];
    sceVu0FVECTOR mPos;             // +0x30
};

extern "C" void RotVectorY(float *, float *, short);

static inline unsigned char edge_side(float *v0, float *pA, CAMERA_AT_EDGE *pO)
{
    float dx = (pO->mP0[0] + pO->mP1[0]) / 2.0f - pA[0];
    float dz = (pO->mP0[2] + pO->mP1[2]) / 2.0f - pA[2];
    return v0[0] * dz - dx * v0[2] > 0.0f;
}

static inline void edge_norm(float *norm, float *v0, float *pA, float *pB, CAMERA_AT_EDGE *pO)
{
    v0[0] = pB[0] - pA[0];
    v0[1] = 0.0f;
    v0[2] = pB[2] - pA[2];
    v0[3] = 1.0f;
    if (edge_side(v0, pA, pO) != 0) {
        RotVectorY(norm, v0, -1024);
    } else {
        RotVectorY(norm, v0, 1024);
    }
}

static inline float edge_dist(float *pos, float *p, float *norm)
{
    sceVu0FVECTOR d;

    d[0] = pos[0] - p[0];
    d[2] = pos[2] - p[2];
    return d[0] * norm[0] + d[2] * norm[2];
}

float Get_param(float * Pos, CAMERA_AT_EDGE * pEdge)
{
    CAMERA_AT_EDGE * pEdge_f;
    sceVu0FVECTOR norm_f;
    sceVu0FVECTOR norm_b;
    sceVu0FVECTOR v0;
    float dl;

    pEdge_f = pEdge + 1;
    edge_norm(norm_b, v0, pEdge->mP0, pEdge->mP1, pEdge_f);
    edge_norm(norm_f, v0, pEdge_f->mP1, pEdge_f->mP0, pEdge);
    dl = edge_dist(Pos, pEdge->mP0, norm_b);
    return dl / (dl + edge_dist(Pos, pEdge_f->mP1, norm_f));
}

#endif
