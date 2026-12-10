// Recovered from calc.cpp: Vu0_rot_trans_pers_Zofs_Scis at 0x130350, 892 bytes.
// Vu0_rot_trans_pers_Zofs_Scis (asm-only list; statics as externs; vu0.h copies)

#ifndef RECOVERED_VU0_ROT_TRANS_PERS_ZOFS_SCIS_CPP
#define RECOVERED_VU0_ROT_TRANS_PERS_ZOFS_SCIS_CPP

// Vu0_rot_trans_pers_Zofs_Scis at 0x130350, 892 bytes.

#include "include/vu0.h"

struct SCIS_VTX {
    sceVu0FVECTOR v;    // +0x00
    float s;            // +0x10
    float t;            // +0x14
    float q;            // +0x18
    int col;            // +0x1c
};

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

extern NodeArraySet scissorflip;
extern ScissorPlaneArray planeset;
extern Node node;

void PushTriangleNodeArray(NodeArraySet *set, Node *nod, int mode);
int Vu0_rot_trans_pers_NClip_Zofs(int *pOut, float *pIn, float (*mt)[4], float *divw, int zofs);
void ScissorTriangle(NodeArraySet *set, ScissorPlaneArray *planes);

int Vu0_rot_trans_pers_Zofs_Scis(SCIS_VTX *pVout, SCIS_VTX *pVin, float (*mtWc)[4], int zofs)
{
    int i;
    int f;
    float divw;
    sceVu0FVECTOR clip;
    sceVu0FVECTOR stq;

    f = 0;
    scissorflip.push = 0;
    scissorflip.flip = 0;
    scissorflip.src = &scissorflip.buf[scissorflip.flip];
    scissorflip.dst = &scissorflip.buf[!scissorflip.flip];
    scissorflip.src->num = 0;
    scissorflip.dst->num = 0;
    scissorflip.tri.num = 3;
    planeset.num = 6;
    planeset.plane[0].b = 0x820;
    planeset.plane[0].a = 0x12;
    planeset.plane[1].b = 0x410;
    planeset.plane[1].a = 2;
    planeset.plane[2].b = 0x208;
    planeset.plane[2].a = 0x11;
    planeset.plane[3].b = 0x104;
    planeset.plane[3].a = 1;
    planeset.plane[4].b = 0x82;
    planeset.plane[4].a = 0x10;
    planeset.plane[5].b = 0x41;
    planeset.plane[5].a = 0;

    for (i = 0; i < 3; i++) {
        sceVu0ApplyMatrix(clip, mtWc, pVin[i].v);
        stq[0] = pVin[i].s;
        stq[1] = pVin[i].t;
        stq[2] = 0.0f;
        stq[3] = 0.0f;
        Vu0CopyVector(node.m0, pVin[i].v);
        Vu0CopyVectorMove(node.m30, stq);
        Vu0CopyVectorMove(node.m40, clip);
        PushTriangleNodeArray(&scissorflip, &node, 0);
        if (Vu0_rot_trans_pers_NClip_Zofs((int *)&pVout[i], (float *)&pVin[i], mtWc, &divw, zofs)) {
            pVout[i].s = divw * pVin[i].s;
            pVout[i].t = divw * pVin[i].t;
            pVout[i].q = divw;
            pVout[i].col = pVin[i].col;
        } else {
            f = 1;
        }
    }
    if (f) {
        ScissorTriangle(&scissorflip, &planeset);
        for (i = 0; i < scissorflip.src->num; i++) {
            divw = 1.0f;
            Vu0_rot_trans_pers_NClip_Zofs((int *)&pVout[i], (float *)&scissorflip.src->node[i], mtWc, &divw, zofs);
            pVout[i].s = divw * scissorflip.src->node[i].m30[0];
            pVout[i].t = divw * scissorflip.src->node[i].m30[1];
            pVout[i].q = divw;
            pVout[i].col = pVin->col;
        }
    }
    return i;
}

#endif
