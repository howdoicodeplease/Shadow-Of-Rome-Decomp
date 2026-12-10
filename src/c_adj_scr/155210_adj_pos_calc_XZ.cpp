// Recovered from c_adj_scr.cpp: adj_pos_calc_XZ at 0x155210, 596 bytes.
// adj_pos_calc_XZ

// Recovered from c_adj_scr.cpp: adj_pos_calc_XZ at 0x155210, 596 bytes.
// Pushes the cylinder out of a hit on the XZ plane. Positions are flattened
// (Y = 0). The push direction is from the hit point to the cylinder; it is
// flipped when it faces against the hit side (taken from the old position,
// or from the polygon normal for flagged polygons and for a character that
// is standing still). The new position is the cylinder position moved by
// radius + 2 along that direction, less the current overlap.
// The extra adjvec1[1] = 0 after the zero initializer is in the retail code
// (a separate store after the clearing loop).

#ifndef RECOVERED_ADJ_POS_CALC_XZ_CPP
#define RECOVERED_ADJ_POS_CALC_XZ_CPP

#include "include/vu0.h"

class classCHARACTER {
public:
    unsigned char _pad_0[0x4c8];
    signed char m4c8;               // +0x4c8
};

struct ADJ_SCR_FORM_WORK {
    unsigned char _pad_0[0x10];
    float mRadius;                  // +0x10
};

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[0x28];
    unsigned int mFlag;             // +0x28
    unsigned char _pad_2c[4];
    sceVu0FVECTOR mNormal;          // +0x30
};

float Vu0_distance(float *v0, float *v1);

class classADJ_SCR_CYLINDER {
public:
    unsigned char _pad_0[4];
    classCHARACTER *mpChr;          // +0x4
    unsigned char _pad_8[0x28];
    sceVu0FVECTOR mPos;             // +0x30
    unsigned char _pad_40[0x10];
    sceVu0FVECTOR mPos_old;         // +0x50
    int adj_pos_calc_XZ(float *new_pos, float *is_pos, ADJ_SCR_FORM_WORK *pForm, ADJ_SCR_PRIM_POLY3 *pPoly, float *movvec);
};

int classADJ_SCR_CYLINDER::adj_pos_calc_XZ(float *new_pos, float *is_pos, ADJ_SCR_FORM_WORK *pForm, ADJ_SCR_PRIM_POLY3 *pPoly, float *movvec)
{
    sceVu0FVECTOR adjvec1 = {0.0f, 0.0f, 0.0f, 0.0f};
    sceVu0FVECTOR vec;
    sceVu0FVECTOR vec2;
    sceVu0FVECTOR pos_xz;
    sceVu0FVECTOR pos_old_xz;
    sceVu0FVECTOR is_pos_xz;
    float dis;
    float inner;
    int adj_flag = 0;
    classCHARACTER *pChr;
    int no_move_flag;

    adjvec1[1] = 0.0f;
    sceVu0CopyVector(pos_xz, mPos);
    sceVu0CopyVector(pos_old_xz, mPos_old);
    sceVu0CopyVector(is_pos_xz, is_pos);
    pos_xz[1] = pos_old_xz[1] = is_pos_xz[1] = 0.0f;
    dis = Vu0_distance(is_pos_xz, pos_xz);
    sceVu0SubVector(vec, pos_xz, is_pos_xz);
    sceVu0Normalize(vec, vec);
    sceVu0SubVector(vec2, pos_old_xz, is_pos_xz);
    sceVu0Normalize(vec2, vec2);
    no_move_flag = 0;
    pChr = mpChr;
    if (pChr != 0 && pChr->m4c8 == 1) {
        if (((movvec[0] < 0.0f) ? -movvec[0] : movvec[0]) < 0.005f &&
            ((movvec[2] < 0.0f) ? -movvec[2] : movvec[2]) < 0.005f) {
            no_move_flag = 1;
        }
    }
    if ((pPoly->mFlag & 0x20) || no_move_flag) {
        sceVu0CopyVector(vec2, pPoly->mNormal);
    }
    inner = sceVu0InnerProduct(vec, vec2);
    if (inner < 0.0f) {
        sceVu0ScaleVector(vec, vec, -1.0f);
    } else {
        dis = -dis;
    }
    dis = 2.0f + (pForm->mRadius + dis);
    sceVu0ScaleVector(adjvec1, vec, dis);
    sceVu0AddVector(new_pos, adjvec1, mPos);
    adj_flag |= 1;
    return adj_flag;
}

#endif
