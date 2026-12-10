// Recovered from c_race_route.cpp: border_rect_calc at 0x2b1350, 300 bytes.
// border_rect_calc

// Recovered from c_race_route.cpp: border_rect_calc at 0x2b1350, 300 bytes.
// Sets pNode0's XZ bounding box to enclose the edge points of pNode0 and
// pNode1.

#ifndef RECOVERED_BORDER_RECT_CALC_CPP
#define RECOVERED_BORDER_RECT_CALC_CPP

#include "include/vu0.h"

struct RACE_ROUTE_NODE {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mEdge0;           // +0x30
    sceVu0FVECTOR mEdge1;           // +0x40
    float mMin[2];                  // +0x50
    float mMax[2];                  // +0x58
};

void border_rect_calc(RACE_ROUTE_NODE *pNode0, RACE_ROUTE_NODE *pNode1)
{
    sceVu0FVECTOR vec[4];
    int i;

    sceVu0CopyVector(vec[0], pNode0->mEdge0);
    sceVu0CopyVector(vec[1], pNode0->mEdge1);
    sceVu0CopyVector(vec[2], pNode1->mEdge0);
    sceVu0CopyVector(vec[3], pNode1->mEdge1);
    pNode0->mMin[0] = 3.4028235e38f;
    pNode0->mMin[1] = 3.4028235e38f;
    pNode0->mMax[0] = -3.4028235e38f;
    pNode0->mMax[1] = -3.4028235e38f;
    for (i = 0; i < 4; i++) {
        if (!(pNode0->mMin[0] <= vec[i][0])) {
            pNode0->mMin[0] = vec[i][0];
        }
        if (pNode0->mMax[0] < vec[i][0]) {
            pNode0->mMax[0] = vec[i][0];
        }
        if (!(pNode0->mMin[1] <= vec[i][2])) {
            pNode0->mMin[1] = vec[i][2];
        }
        if (pNode0->mMax[1] < vec[i][2]) {
            pNode0->mMax[1] = vec[i][2];
        }
    }
}

#endif
