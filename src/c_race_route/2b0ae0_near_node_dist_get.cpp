// Recovered from c_race_route.cpp: near_node_dist_get at 0x2b0ae0, 200 bytes.
// retail passes pos as both segment end and point in the first call (original bug kept)

#ifndef RECOVERED_NEAR_NODE_DIST_GET_CPP
#define RECOVERED_NEAR_NODE_DIST_GET_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);

struct RACE_ROUTE_NODE {
    unsigned char _pad_0[8];
    RACE_ROUTE_NODE* pNext;
    unsigned char _pad_c[0x10 - 0xc];
    sceVu0FVECTOR pos;
};

int Calc_point_for_segment(float* is_point, float* vert1, float* vert2, float* point);
int Calc_point_for_line(float* is_point, float* vert1, float* vert2, float* point);

class classRACE_ROUTE {
public:
    float near_node_dist_get(RACE_ROUTE_NODE* pNode, float* pos);
};

float classRACE_ROUTE::near_node_dist_get(RACE_ROUTE_NODE* pNode, float* pos)
{
    RACE_ROUTE_NODE* pDst_node = pNode->pNext;
    sceVu0FVECTOR ispos0;
    if (Calc_point_for_segment(ispos0, pNode->pos, pos, pos)) {
        return sqrtf((ispos0[0] - pNode->pos[0]) * (ispos0[0] - pNode->pos[0]) +
                     (ispos0[2] - pNode->pos[2]) * (ispos0[2] - pNode->pos[2]));
    }
    Calc_point_for_line(ispos0, pNode->pos, pDst_node->pos, pos);
    return -sqrtf((ispos0[0] - pNode->pos[0]) * (ispos0[0] - pNode->pos[0]) +
                  (ispos0[2] - pNode->pos[2]) * (ispos0[2] - pNode->pos[2]));
}

#endif
