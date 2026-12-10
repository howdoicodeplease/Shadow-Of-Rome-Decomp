// Recovered from c_race_route.cpp: node_area_inner_check at 0x2b0df0, 320 bytes.
// node_area_inner_check

// Recovered from c_race_route.cpp: node_area_inner_check at 0x2b0df0, 320 bytes.
// Tests whether pos lies inside the quad spanned by the two edge points of
// pNode0 and pNode1, on the XZ plane. Walking the four corners in order,
// pos must be on the inner (upward normal) side of every edge.

#ifndef RECOVERED_NODE_AREA_INNER_CHECK_CPP
#define RECOVERED_NODE_AREA_INNER_CHECK_CPP

#include "include/vu0.h"

struct RACE_ROUTE_NODE {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mEdge0;           // +0x30
    sceVu0FVECTOR mEdge1;           // +0x40
};

int node_area_inner_check(float *pos, RACE_ROUTE_NODE *pNode0, RACE_ROUTE_NODE *pNode1)
{
    sceVu0FVECTOR vec[4];
    sceVu0FVECTOR tvec0;
    sceVu0FVECTOR tvec1;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR normal = {0.0f, 1.0f, 0.0f, 0.0f};
    int i;

    sceVu0CopyVector(vec[0], pNode0->mEdge0);
    sceVu0CopyVector(vec[1], pNode0->mEdge1);
    sceVu0CopyVector(vec[2], pNode1->mEdge1);
    sceVu0CopyVector(vec[3], pNode1->mEdge0);
    vec[0][1] = vec[1][1] = vec[2][1] = vec[3][1] = 0.0f;
    sceVu0CopyVector(pos0, pos);
    pos0[1] = 0.0f;
    for (i = 0; i < 4; i++) {
        sceVu0SubVector(tvec0, vec[(i + 1) & 3], vec[i]);
        sceVu0SubVector(tvec1, pos0, vec[i]);
        sceVu0OuterProduct(tvec0, tvec0, tvec1);
        sceVu0Normalize(tvec0, tvec0);
        if (sceVu0InnerProduct(tvec0, normal) < 0.0f) {
            return 0;
        }
    }
    return 1;
}

#endif
