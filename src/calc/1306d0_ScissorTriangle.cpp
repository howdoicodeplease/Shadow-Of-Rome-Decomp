// Recovered from calc.cpp: ScissorTriangle at 0x1306d0, 1424 bytes.
// ScissorTriangle (asm-only list; needs vu0.h Vu0ClipW2At64)

#ifndef RECOVERED_SCISSORTRIANGLE_CPP
#define RECOVERED_SCISSORTRIANGLE_CPP

// ScissorTriangle at 0x1306d0, 1424 bytes.

#include "include/vu0.h"

struct Node {
    sceVu0FVECTOR m0;   // +0x00
    sceVu0FVECTOR m10;  // +0x10
    sceVu0FVECTOR m20;  // +0x20
    sceVu0FVECTOR m30;  // +0x30
    sceVu0FVECTOR m40;  // +0x40
};

struct NodeArray {
    Node node[10];      // +0x000
    int num;            // +0x320
};

struct NodeArraySet {
    NodeArray tri;      // +0x000
    NodeArray buf[2];   // +0x330
    NodeArray *src;     // +0x990
    NodeArray *dst;     // +0x994
    int push;           // +0x998
    int flip;           // +0x99c
};

struct ScissorPlane {
    int a;
    int b;
};

struct ScissorPlaneArray {
    ScissorPlane plane[6];  // +0x00
    int num;                // +0x30
};

#define PUSH_NODE(arr, n) { \
    Node *d = &(arr)->node[(arr)->num++]; \
    Vu0CopyVectorMoveI(d->m0, (n)->m0); \
    Vu0CopyVectorMoveI(d->m10, (n)->m10); \
    Vu0CopyVectorMoveI(d->m20, (n)->m20); \
    Vu0CopyVectorMoveI(d->m30, (n)->m30); \
    Vu0CopyVectorMoveI(d->m40, (n)->m40); }

void ScissorTriangle(NodeArraySet *scissorflip, ScissorPlaneArray *planeset)
{
    int i;
    int j;
    int clip;
    int mask;
    int xyz;
    float sgn;
    ScissorPlane *plane;
    NodeArray *inarray;
    NodeArray *outarray;
    Node *currN;
    Node *nextN;
    Node interN;
    float t;
    float r;

    inarray = &scissorflip->tri;
    outarray = scissorflip->dst;
    for (i = 0; i < planeset->num; i++) {
        plane = &planeset->plane[i];
        sgn = (plane->a & 0x10) ? -1.0 : 1.0;
        mask = plane->b;
        xyz = plane->a & 0xf;
        for (j = 0; j < inarray->num; j++) {
            currN = &inarray->node[j];
            nextN = &inarray->node[(j + 1) % inarray->num];
            clip = mask & Vu0ClipW2At64(currN, nextN);
            if (clip == 0) {
                PUSH_NODE(outarray, currN);
            } else if ((clip & 0x3f) && (clip & 0xfc0)) {
            } else if ((clip & 0x3f) && !(clip & 0xfc0)) {
                r = (currN->m40[xyz] - sgn * currN->m40[3]) /
                    ((currN->m40[xyz] - sgn * currN->m40[3]) - (nextN->m40[xyz] - sgn * nextN->m40[3]));
                r = (r < 0.0f) ? -r : r;
                t = 1.0f - r;
                sceVu0InterVector(interN.m0, currN->m0, nextN->m0, t);
                sceVu0InterVector(interN.m30, currN->m30, nextN->m30, t);
                sceVu0InterVector(interN.m20, currN->m20, nextN->m20, t);
                sceVu0InterVector(interN.m40, currN->m40, nextN->m40, t);
                PUSH_NODE(outarray, currN);
                PUSH_NODE(outarray, &interN);
            } else if (!(clip & 0x3f) && (clip & 0xfc0)) {
                r = (nextN->m40[xyz] - sgn * nextN->m40[3]) /
                    ((nextN->m40[xyz] - sgn * nextN->m40[3]) - (currN->m40[xyz] - sgn * currN->m40[3]));
                r = (r < 0.0f) ? -r : r;
                t = 1.0f - r;
                sceVu0InterVector(interN.m0, nextN->m0, currN->m0, t);
                sceVu0InterVector(interN.m30, nextN->m30, currN->m30, t);
                sceVu0InterVector(interN.m20, nextN->m20, currN->m20, t);
                sceVu0InterVector(interN.m40, nextN->m40, currN->m40, t);
                PUSH_NODE(outarray, &interN);
            }
        }
        scissorflip->flip = !scissorflip->flip;
        scissorflip->src = &scissorflip->buf[scissorflip->flip];
        scissorflip->dst = &scissorflip->buf[!scissorflip->flip];
        scissorflip->dst->num = 0;
        inarray = scissorflip->src;
        outarray = scissorflip->dst;
    }
}

#endif
