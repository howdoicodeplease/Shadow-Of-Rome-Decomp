// Recovered from c_race_route.cpp: near_node_get at 0x2b0f30, 420 bytes.
// near_node_get

// Recovered from c_race_route.cpp: near_node_get at 0x2b0f30, 420 bytes.
// Finds the route node whose area contains pos, as near_dir_vector_get
// does. When pDist is given it receives the XZ distance from the node to
// the closest point on its segment, or the negated distance to the
// closest point on the extended line when pos is beyond the segment.

#ifndef RECOVERED_NEAR_NODE_GET_CPP
#define RECOVERED_NEAR_NODE_GET_CPP

#include "include/vu0.h"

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
int Calc_point_for_line(float *out, float *p0, float *p1, float *pos);
extern "C" float sqrtf(float);

class classRACE_ROUTE {
public:
    int mNode_num;                  // +0x0
    RACE_ROUTE_NODE *mpNode;        // +0x4
    RACE_ROUTE_NODE *near_node_get(float *pos, float *pDist);
};

RACE_ROUTE_NODE *classRACE_ROUTE::near_node_get(float *pos, float *pDist)
{
    RACE_ROUTE_NODE *pNode;
    RACE_ROUTE_NODE *pDst_node;
    int i;
    sceVu0FVECTOR ispos0;

    pNode = mpNode;
    if (pNode == 0) {
        return 0;
    }
    for (i = 0; i < mNode_num; i++, pNode++) {
        pDst_node = pNode->mpDst;
        if (pDst_node == 0) {
            continue;
        }
        if (pNode->mMin[0] <= pos[0] && !(pNode->mMax[0] < pos[0]) &&
            pNode->mMin[1] <= pos[2] && !(pNode->mMax[1] < pos[2]) &&
            node_area_inner_check(pos, pNode, pDst_node)) {
            if (Calc_point_for_segment(ispos0, pNode->mPos, pDst_node->mPos, pos)) {
                if (pDist != 0) {
                    *pDist = sqrtf((ispos0[0] - pNode->mPos[0]) * (ispos0[0] - pNode->mPos[0]) +
                                   (ispos0[2] - pNode->mPos[2]) * (ispos0[2] - pNode->mPos[2]));
                }
            } else {
                Calc_point_for_line(ispos0, pNode->mPos, pDst_node->mPos, pos);
                if (pDist != 0) {
                    *pDist = -sqrtf((ispos0[0] - pNode->mPos[0]) * (ispos0[0] - pNode->mPos[0]) +
                                    (ispos0[2] - pNode->mPos[2]) * (ispos0[2] - pNode->mPos[2]));
                }
            }
            return pNode;
        }
    }
    return 0;
}

#endif
