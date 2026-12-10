// Recovered from ctrl01.cpp: get_dist_between_top at 0x29b5c0, 400 bytes.
// small thread clean C

#ifndef RECOVERED_GET_DIST_BETWEEN_TOP_CPP
#define RECOVERED_GET_DIST_BETWEEN_TOP_CPP

// get_dist_between_top  0x29b5c0  (400 bytes)  from ctrl01.cpp
// Race controller: updates this runner's total route distance (distance
// along the route to its nearest node plus whole laps), keeps it from
// going backwards when the node advanced (handling the 39 -> 0 wrap), and
// returns how far behind the leading runner it is.

struct RACE_ROUTE_NODE {
    short mNo;                      // +0x0
    unsigned char _pad_2[6];
    RACE_ROUTE_NODE *mpNext;        // +0x8
    float mLength;                  // +0xc
};

class classRACE_ROUTE {
public:
    unsigned char _pad_0[4];
    RACE_ROUTE_NODE *mpTop;         // +0x4
    RACE_ROUTE_NODE *near_node_get(float *pos, float *pDist);
};

class classCTRL;

struct CTRL01_FREE {
    classCTRL *mpMain;              // +0x0
    unsigned char _pad_4[0x30 - 0x4];
    classCTRL *mpTop;               // +0x30
    unsigned char _pad_34[0x68 - 0x34];
    float mTotal_dist;              // +0x68
    unsigned char _pad_6c[0x76 - 0x6c];
    signed char mLap;               // +0x76
    unsigned char _pad_77;
    unsigned char mNode_id;         // +0x78
};

class classCTRL {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x3a4 - 0xa0];
    CTRL01_FREE *mpFree;            // +0x3a4
};

extern classRACE_ROUTE DAT_00545210;

float get_dist_between_top(classCTRL *pCtrl)
{
    RACE_ROUTE_NODE *pNode_1;
    RACE_ROUTE_NODE *pNode_2;
    CTRL01_FREE *pCf1;
    classCTRL *pTop_ctrl;
    float dist_self;
    float total_dist_old;
    int order;
    int old_id;

    pCf1 = pCtrl->mpFree;
    pTop_ctrl = pCf1->mpMain->mpFree->mpTop;
    pNode_1 = DAT_00545210.near_node_get(pCtrl->mPos, &dist_self);
    pNode_2 = DAT_00545210.mpTop;
    if (pNode_1 == 0)
        return 0.0f;
    if (pNode_2 == 0)
        return 0.0f;
    total_dist_old = pCf1->mTotal_dist;
    for (order = 0; order < pNode_1->mNo; order++) {
        dist_self += pNode_2->mLength;
        pNode_2 = pNode_2->mpNext;
    }
    pCf1 = pCtrl->mpFree;
    pCf1->mTotal_dist = dist_self + (float)(pCf1->mLap * 91200);
    old_id = pCf1->mNode_id;
    pCf1->mNode_id = pNode_1->mNo;
    if (old_id != pNode_1->mNo) {
        if (pNode_1->mNo == 0 && old_id == 39)
            old_id = -1;
        if (pNode_1->mNo == 39 && old_id == 0)
            old_id = 40;
        if (old_id < pNode_1->mNo && pCf1->mTotal_dist < total_dist_old)
            pCf1->mTotal_dist = total_dist_old;
    }
    if (pCtrl == pTop_ctrl)
        return 0.0f;
    return pTop_ctrl->mpFree->mTotal_dist - pCf1->mTotal_dist;
}

#endif
