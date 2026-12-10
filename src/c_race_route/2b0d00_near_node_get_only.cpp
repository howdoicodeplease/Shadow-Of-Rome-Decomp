// Recovered from c_race_route.cpp: near_node_get_only at 0x2b0d00, 236 bytes.
// group1 clean C

#ifndef RECOVERED_NEAR_NODE_GET_ONLY_CPP
#define RECOVERED_NEAR_NODE_GET_ONLY_CPP

// Recovered from c_race_route.cpp: classRACE_ROUTE::near_node_get_only at 0x2b0d00, 236 bytes.
// First route node whose x/z bounding box holds the position and whose
// area towards the next node contains it.

struct RACE_ROUTE_NODE {
    unsigned char _pad_0[8];
    RACE_ROUTE_NODE *mpNext;        // +0x08
    unsigned char _pad_c[0x50 - 0xc];
    float mMin_x;                   // +0x50
    float mMin_z;                   // +0x54
    float mMax_x;                   // +0x58
    float mMax_z;                   // +0x5c
    unsigned char _pad_60[0x80 - 0x60];
};

int node_area_inner_check(float *, RACE_ROUTE_NODE *, RACE_ROUTE_NODE *);

class classRACE_ROUTE {
public:
    int mNode_num;                  // +0x0
    RACE_ROUTE_NODE *mpNode;        // +0x4
    RACE_ROUTE_NODE *near_node_get_only(float *pos);
};

RACE_ROUTE_NODE *classRACE_ROUTE::near_node_get_only(float *pos)
{
    RACE_ROUTE_NODE *pNode = mpNode;
    int i;

    if (pNode == 0) {
        return 0;
    }
    for (i = 0; i < mNode_num; i++, pNode++) {
        if (pNode->mpNext != 0
            && pNode->mMin_x <= pos[0] && pNode->mMax_x >= pos[0]
            && pNode->mMin_z <= pos[2] && pNode->mMax_z >= pos[2]
            && node_area_inner_check(pos, pNode, pNode->mpNext) != 0) {
            return pNode;
        }
    }
    return 0;
}

#endif
