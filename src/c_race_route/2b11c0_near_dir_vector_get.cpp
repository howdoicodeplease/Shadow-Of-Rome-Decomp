// Recovered from c_race_route.cpp: near_dir_vector_get at 0x2b11c0, 380 bytes.
// near_dir_vector_get

// Recovered from c_race_route.cpp: near_dir_vector_get at 0x2b11c0, 380 bytes.
// Finds the route node whose area contains pos (XZ bounding box first, then
// the exact area test against the next node). It returns that node, with
// its direction vector in dvec, the closest point on the node's segment in
// ispos (or the node's own position when there is none) and, when pDir is
// given, the direction's Y angle. Returns 0 if no node contains pos.

#ifndef RECOVERED_NEAR_DIR_VECTOR_GET_CPP
#define RECOVERED_NEAR_DIR_VECTOR_GET_CPP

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
short Dir_get(float x0, float z0, float x1, float z1);

class classRACE_ROUTE {
public:
    int mNode_num;                  // +0x0
    RACE_ROUTE_NODE *mpNode;        // +0x4
    RACE_ROUTE_NODE *near_dir_vector_get(float *pos, float *dvec, short *pDir, float *ispos);
};

RACE_ROUTE_NODE *classRACE_ROUTE::near_dir_vector_get(float *pos, float *dvec, short *pDir, float *ispos)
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
            break;
        }
        if (pNode->mMin[0] <= pos[0] && !(pNode->mMax[0] < pos[0]) &&
            pNode->mMin[1] <= pos[2] && !(pNode->mMax[1] < pos[2]) &&
            node_area_inner_check(pos, pNode, pDst_node)) {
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
    }
    return 0;
}

#endif
