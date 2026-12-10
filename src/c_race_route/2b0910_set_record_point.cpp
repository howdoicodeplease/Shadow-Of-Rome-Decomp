// Recovered from c_race_route.cpp: set_record_point at 0x2b0910, 452 bytes.
// set_record_point

// Recovered from c_race_route.cpp: set_record_point at 0x2b0910, 452 bytes.
// Builds the ring of record points (one per route node, from each node's
// record position) and then, for every node, stores the index of the
// nearest record point (on XZ) that lies behind the node's direction
// turned 90 degrees.

#ifndef RECOVERED_SET_RECORD_POINT_CPP
#define RECOVERED_SET_RECORD_POINT_CPP

#include "include/vu0.h"

extern float DAT_004232f0[];

int Naiseki_ck_xz(float *v0, float *v1);

struct _RACE_RECORD_POS_NODE {
    sceVu0FVECTOR mPos;             // +0x0
    _RACE_RECORD_POS_NODE *mpNext;  // +0x10
    unsigned char _pad_14[0xc];
};

struct RACE_ROUTE_NODE {
    unsigned char _pad_0[8];
    RACE_ROUTE_NODE *mpDst;         // +0x8
    unsigned char _pad_c[4];
    sceVu0FVECTOR mPos;             // +0x10
    sceVu0FVECTOR mDir;             // +0x20
    unsigned char _pad_30[0x30];
    sceVu0FVECTOR mRecord_pos;      // +0x60
    int mRecord_no;                 // +0x70
};

class classRACE_ROUTE {
public:
    int mNode_num;                  // +0x0
    RACE_ROUTE_NODE *mpNode;        // +0x4
    unsigned char _pad_8[8];
    _RACE_RECORD_POS_NODE mRecord[1]; // +0x10
    void set_record_point(void);
};

void classRACE_ROUTE::set_record_point(void)
{
    RACE_ROUTE_NODE *pNode;
    RACE_ROUTE_NODE *pNode_next;
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    float dist;
    float near_dist;
    int i;
    int j;
    int best_no;
    int point_num;

    pNode = mpNode;
    if (pNode == 0) {
        return;
    }
    point_num = 0;
    for (i = 0; i < mNode_num; i++) {
        Vu0CopyVector(mRecord[i].mPos, pNode->mRecord_pos);
        mRecord[i].mpNext = &mRecord[i + 1];
        point_num++;
        pNode = pNode->mpDst;
    }
    mRecord[point_num - 1].mpNext = &mRecord[0];
    pNode = mpNode;
    for (i = 0; i < mNode_num; i++) {
        pNode_next = pNode->mpDst;
        near_dist = 1.0e9f;
        best_no = 0;
        {
            float s0 = DAT_004232f0[1024 & 0xfff];
            float c0 = DAT_004232f0[(1024 + 0x400) & 0xfff];
            float x = pNode->mDir[0];
            v0[0] = pNode->mDir[2] * s0 + x * c0;
            v0[1] = pNode->mDir[1];
            v0[2] = pNode->mDir[2] * c0 - x * s0;
        }
        for (j = 0; j < point_num; j++) {
            sceVu0SubVector(v1, mRecord[j].mPos, pNode->mPos);
            if (!Naiseki_ck_xz(v0, v1)) {
                dist = (mRecord[j].mPos[0] - pNode->mPos[0]) * (mRecord[j].mPos[0] - pNode->mPos[0]) +
                       (mRecord[j].mPos[2] - pNode->mPos[2]) * (mRecord[j].mPos[2] - pNode->mPos[2]);
                if (dist < near_dist) {
                    near_dist = dist;
                    best_no = j;
                }
            }
        }
        pNode->mRecord_no = best_no;
        pNode = pNode_next;
    }
}

#endif
