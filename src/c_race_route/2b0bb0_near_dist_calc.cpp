// Recovered from c_race_route.cpp: near_dist_calc at 0x2b0bb0, 336 bytes.
// near_dist_calc(node): inline node helper

#ifndef RECOVERED_NEAR_DIST_CALC_CPP
#define RECOVERED_NEAR_DIST_CALC_CPP

// Recovered from c_race_route.cpp: near_dist_calc at 0x2b0bb0, 336 bytes.
// Signed XZ distance from pos to the given node's route segment: positive
// on one side of the route direction, negative on the other. The node part
// is an inlined helper; its unused angle output survives in retail as an
// unreachable store through a null pointer.

#ifndef RECOVERED_NEAR_DIST_CALC_NODE_CPP
#define RECOVERED_NEAR_DIST_CALC_NODE_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);
void Vu0_make_matrix_Y(float (*m)[4], short rot);

struct RACE_ROUTE_NODE {
    unsigned char _pad_0[8];
    RACE_ROUTE_NODE *mpDst;         // +0x8
    unsigned char _pad_c[4];
    sceVu0FVECTOR mPos;             // +0x10
    sceVu0FVECTOR mDir;             // +0x20
    unsigned char _pad_30[0x20];
    float mMin[2];                  // +0x50
    float mMax[2];                  // +0x58
    unsigned char _pad_60[0x20];
};

int node_area_inner_check(float *pos, RACE_ROUTE_NODE *pNode, RACE_ROUTE_NODE *pDst_node);
int Calc_point_for_segment(float *out, float *p0, float *p1, float *pos);
short Dir_get(float x0, float z0, float x1, float z1);

class classRACE_ROUTE {
public:
    int mNode_num;                  // +0x0
    RACE_ROUTE_NODE *mpNode;        // +0x4
    RACE_ROUTE_NODE *node_dir_vector_get(RACE_ROUTE_NODE *pNode, float *pos, float *dvec, short *pDir, float *ispos)
    {
        RACE_ROUTE_NODE *pDst_node;
        sceVu0FVECTOR ispos0;

        if (mpNode == 0) {
            return 0;
        }
        pDst_node = pNode->mpDst;
        sceVu0CopyVector(dvec, pNode->mDir);
        if (Calc_point_for_segment(ispos0, pNode->mPos, pDst_node->mPos, pos)) {
            sceVu0CopyVector(ispos, ispos0);
        } else {
            sceVu0CopyVector(ispos, pNode->mPos);
        }
        if (pDir != 0) {
            *pDir = Dir_get(0.0f, 0.0f, dvec[0], dvec[2]);
        }
        return pNode;
    }
    float near_dist_calc(RACE_ROUTE_NODE *pNode, float *pos);
};

float classRACE_ROUTE::near_dist_calc(RACE_ROUTE_NODE *pNode, float *pos)
{
    sceVu0FVECTOR dvec;
    sceVu0FVECTOR ispos;
    sceVu0FVECTOR dvec2;
    float dist;
    sceVu0FMATRIX m;

    if (pNode == 0) {
        return 0.0f;
    }
    node_dir_vector_get(pNode, pos, dvec, 0, ispos);
    dist = sqrtf((ispos[2] - pos[2]) * (ispos[2] - pos[2]) + (ispos[0] - pos[0]) * (ispos[0] - pos[0]));
    Vu0_make_matrix_Y(m, 1024);
    sceVu0ApplyMatrix(dvec, m, dvec);
    sceVu0SubVector(dvec2, ispos, pos);
    if (sceVu0InnerProduct(dvec, dvec2) < 0.0f) {
        dist = -dist;
    }
    return dist;
}

#endif

#endif
