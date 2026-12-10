// Recovered from calc.cpp: PushTriangleNodeArray at 0x130c60, 236 bytes.
// group 2 match found unregistered by tools/unregistered.py

#ifndef RECOVERED_PUSHTRIANGLENODEARRAY_CPP
#define RECOVERED_PUSHTRIANGLENODEARRAY_CPP

// Recovered from calc.cpp: PushTriangleNodeArray at 0x130c60, 236 bytes.

#ifndef RECOVERED_PUSH_TRIANGLE_NODE_ARRAY_CPP
#define RECOVERED_PUSH_TRIANGLE_NODE_ARRAY_CPP

#include "include/vu0.h"

struct Node {
    sceVu0FVECTOR m0;              // +0x00
    sceVu0FVECTOR m10;             // +0x10
    sceVu0FVECTOR m20;             // +0x20
    sceVu0FVECTOR m30;             // +0x30
    sceVu0FVECTOR m40;             // +0x40
};

class NodeArraySet {
public:
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR m10;             // +0x10
    sceVu0FVECTOR m20;             // +0x20
    unsigned char _pad_30[0x60 - 0x30];
    sceVu0FVECTOR m60;             // +0x60
    sceVu0FVECTOR m70;             // +0x70
    unsigned char _pad_80[0xb0 - 0x80];
    sceVu0FVECTOR mb0;             // +0xb0
    sceVu0FVECTOR mc0;             // +0xc0
    unsigned char _pad_d0[0x998 - 0xd0];
    int m998;                      // +0x998
};

void PushTriangleNodeArray(NodeArraySet * set, Node * nod, int mode)
{
    if (mode) {
        sceVu0CopyVector(set->m10, nod->m10);
        sceVu0CopyVector(set->m60, nod->m10);
        sceVu0CopyVector(set->mb0, nod->m10);
        sceVu0CopyVector(set->m20, nod->m20);
        sceVu0CopyVector(set->m70, nod->m20);
        sceVu0CopyVector(set->mc0, nod->m20);
    }
    Node * dst = (Node *)((char *)set + (set->m998)++ * 80);
    sceVu0CopyVector(dst->m0, nod->m0);
    sceVu0CopyVector(dst->m10, nod->m10);
    sceVu0CopyVector(dst->m20, nod->m20);
    sceVu0CopyVector(dst->m30, nod->m30);
    sceVu0CopyVector(dst->m40, nod->m40);
    set->m998 = set->m998 % 3;
}

#endif

#endif
