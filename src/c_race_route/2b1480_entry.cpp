// Recovered from c_race_route.cpp: entry at 0x2b1480, 616 bytes.
// classRACE_ROUTE::entry

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

// Recovered from c_race_route.cpp: classRACE_ROUTE::entry at 0x2b1480, 616 bytes.
// Builds the route from a route file. Nodes are placed in file order by
// their order number; each gets its position, record position and two edge
// points (half widths left and right, turned by the node's Y angle). The
// nodes are linked into a ring, then each gets its direction and length to
// the next node and its bounding box. Returns the node array, or 0 when the
// allocation fails.

#ifndef RECOVERED_RACE_ROUTE_ENTRY_CPP
#define RECOVERED_RACE_ROUTE_ENTRY_CPP

#include "include/vu0.h"

class classHEAP {
public:
    unsigned int malloc(unsigned int size, int align_mask);
};

extern char DAT_004bd6c0[] __attribute__((section(".data")));

void Vu0_make_matrix_Y(float (*m)[4], short rot);
float Vu0_distance(float *v0, float *v1);

struct RACE_ROUTE_FILE_HEAD {
    unsigned char _pad_0[4];
    int mNode_num;                  // +0x4
    unsigned char _pad_8[8];
};

struct RACE_ROUTE_FILE_NODE {
    unsigned char _pad_0[2];
    signed char mAttr;              // +0x2
    unsigned char _pad_3[9];
    short mOrder;                   // +0xc
    unsigned char _pad_e[0x12];
    sceVu0FVECTOR mPos;             // +0x20
    float mWidth_r;                 // +0x30
    float mWidth_l;                 // +0x34
    short mRot_y;                   // +0x38
    unsigned char _pad_3a[6];
    sceVu0FVECTOR mRecord_pos;      // +0x40
};

struct RACE_ROUTE_NODE {
    short mNo;                      // +0x0
    signed char mAttr;              // +0x2
    unsigned char _pad_3;
    RACE_ROUTE_NODE *mpPrev;        // +0x4
    RACE_ROUTE_NODE *mpDst;         // +0x8
    float mLength;                  // +0xc
    sceVu0FVECTOR mPos;             // +0x10
    sceVu0FVECTOR mDir;             // +0x20
    sceVu0FVECTOR mEdge0;           // +0x30
    sceVu0FVECTOR mEdge1;           // +0x40
    unsigned char _pad_50[0x10];
    sceVu0FVECTOR mRecord_pos;      // +0x60
    unsigned char _pad_70[0x10];
};

void border_rect_calc(RACE_ROUTE_NODE *pNode0, RACE_ROUTE_NODE *pNode1);

class classRACE_ROUTE {
public:
    int mNode_num;                  // +0x0
    RACE_ROUTE_NODE *mpNode;        // +0x4
    RACE_ROUTE_NODE *entry(signed char *pFile);
};

RACE_ROUTE_NODE *classRACE_ROUTE::entry(signed char *pFile)
{
    RACE_ROUTE_FILE_HEAD *pHead;
    RACE_ROUTE_FILE_NODE *pSrc_node;
    RACE_ROUTE_FILE_NODE *pFile_node;
    RACE_ROUTE_FILE_NODE *pFile_node2;
    RACE_ROUTE_NODE *pNow_node;
    RACE_ROUTE_NODE *pPrev_node;
    RACE_ROUTE_NODE *pNext_node;
    int size;
    int order;
    int i;

    pHead = (RACE_ROUTE_FILE_HEAD *)pFile;
    mNode_num = pHead->mNode_num;
    size = mNode_num * sizeof(RACE_ROUTE_NODE);
    mpNode = (RACE_ROUTE_NODE *)((classHEAP *)DAT_004bd6c0)->malloc(size, 16);
    pNow_node = mpNode;
    if (pNow_node == 0) {
        return 0;
    }
    pSrc_node = (RACE_ROUTE_FILE_NODE *)(pFile + sizeof(RACE_ROUTE_FILE_HEAD));
    pPrev_node = 0;
    for (order = 0; order < mNode_num; order++, pNow_node++) {
        pFile_node2 = pSrc_node;
        pFile_node = 0;
        for (i = 0; i < mNode_num; i++, pFile_node2++) {
            if (pFile_node2->mOrder == order) {
                pFile_node = pFile_node2;
                break;
            }
        }
        if (pFile_node == 0) {
            continue;
        }
        pNow_node->mNo = pFile_node->mOrder;
        pNow_node->mAttr = pFile_node->mAttr;
        pNow_node->mpDst = 0;
        {
            sceVu0FVECTOR tvec;
            sceVu0FVECTOR tvec2;
            sceVu0FMATRIX m;

            Vu0CopyVector(pNow_node->mPos, pFile_node->mPos);
            Vu0CopyVectorMove(pNow_node->mRecord_pos, pFile_node->mRecord_pos);
            Vu0CopyVectorMove(tvec, pFile_node->mPos);
            tvec[3] = 1.0f;
            Vu0_make_matrix_Y(m, pFile_node->mRot_y);
            sceVu0TransMatrix(m, m, tvec);
            tvec[0] = tvec[1] = 0.0f;
            tvec[2] = pFile_node->mWidth_r;
            tvec[3] = 1.0f;
            tvec2[0] = tvec2[1] = 0.0f;
            tvec2[2] = -pFile_node->mWidth_l;
            tvec2[3] = 1.0f;
            sceVu0ApplyMatrix(pNow_node->mEdge0, m, tvec);
            sceVu0ApplyMatrix(pNow_node->mEdge1, m, tvec2);
        }
        if (pPrev_node != 0) {
            pPrev_node->mpDst = pNow_node;
        }
        pNow_node->mpPrev = pPrev_node;
        pPrev_node = pNow_node;
    }
    pNow_node = &mpNode[mNode_num - 1];
    mpNode->mpPrev = pNow_node;
    pNow_node->mpDst = mpNode;
    pNow_node = mpNode;
    for (order = 0; order < mNode_num; order++) {
        pNext_node = pNow_node->mpDst;
        sceVu0SubVector(pNow_node->mDir, pNext_node->mPos, pNow_node->mPos);
        sceVu0Normalize(pNow_node->mDir, pNow_node->mDir);
        pNow_node->mLength = Vu0_distance(pNow_node->mPos, pNext_node->mPos);
        border_rect_calc(pNow_node, pNext_node);
        pNow_node = pNext_node;
    }
    return mpNode;
}

#endif

#endif
