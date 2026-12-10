// Recovered from c_race_route.cpp: get_next_node_record_point at 0x2b07a0, 356 bytes.
// get_next_node_record_point: temp order s,c,x,z,y

// Recovered from c_race_route.cpp: get_next_node_record_point at 0x2b07a0,
// 356 bytes.
// Walks the 8 record points of the node's ring and picks the nearest one
// (on XZ) that pos is in front of, judged by the segment direction turned
// 90 degrees. rpos receives the point after it, and vec the step from the
// chosen point to that next point.

#ifndef RECOVERED_GET_NEXT_NODE_RECORD_POINT_CPP
#define RECOVERED_GET_NEXT_NODE_RECORD_POINT_CPP

#include "include/vu0.h"

extern float DAT_004232f0[];

int Naiseki_ck_xz(float *v0, float *v1);

struct _RACE_RECORD_POS_NODE {
    sceVu0FVECTOR mPos;             // +0x0
    _RACE_RECORD_POS_NODE *mpNext;  // +0x10
    unsigned char _pad_14[0xc];
};

struct RACE_ROUTE_NODE {
    unsigned char _pad_0[0x70];
    int mRecord_no;                 // +0x70
};

class classRACE_ROUTE {
public:
    unsigned char _pad_0[0x10];
    _RACE_RECORD_POS_NODE mRecord[1]; // +0x10
    void get_next_node_record_point(RACE_ROUTE_NODE *pNode, float *rpos, float *vec, float *pos);
};

void classRACE_ROUTE::get_next_node_record_point(RACE_ROUTE_NODE *pNode, float *rpos, float *vec, float *pos)
{
    _RACE_RECORD_POS_NODE *pRnode;
    _RACE_RECORD_POS_NODE *pRnode_next;
    _RACE_RECORD_POS_NODE *pRnode_c;
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    float dist;
    float near_dist;
    int i;

    near_dist = 1.0e9f;
    pRnode = &mRecord[pNode->mRecord_no];
    pRnode_c = pRnode;
    for (i = 0; i < 8; i++) {
        pRnode_next = pRnode->mpNext;
        sceVu0SubVector(v0, pRnode_next->mPos, pRnode->mPos);
        {
            float s = DAT_004232f0[1024 & 0xfff];
            float c = DAT_004232f0[(1024 + 0x400) & 0xfff];
            float x = v0[0];
            float z = v0[2];
            float y = v0[1];
            v0[0] = x * c + z * s;
            v0[1] = y;
            v0[2] = z * c - x * s;
        }
        sceVu0SubVector(v1, pos, pRnode->mPos);
        if (Naiseki_ck_xz(v0, v1)) {
            dist = (pRnode->mPos[2] - pos[2]) * (pRnode->mPos[2] - pos[2]) +
                   (pRnode->mPos[0] - pos[0]) * (pRnode->mPos[0] - pos[0]);
            if (dist < near_dist) {
                near_dist = dist;
                pRnode_c = pRnode;
            }
        }
        pRnode = pRnode_next;
    }
    pRnode_next = pRnode_c->mpNext;
    sceVu0CopyVector(rpos, pRnode_next->mPos);
    sceVu0SubVector(vec, pRnode_next->mPos, pRnode_c->mPos);
}

#endif
