// Recovered from c_model_base.cpp: update_matrix at 0x2223a0, 704 bytes.
// update_matrix

#ifndef RECOVERED_UPDATE_MATRIX_CPP
#define RECOVERED_UPDATE_MATRIX_CPP

// Recovered from c_model_base.cpp: classMODEL_BASE::update_matrix at
// 0x2223a0, 704 bytes. Rebuilds the model's matrices unless frozen: its
// own direction matrix (unless locked), then each joint's world matrix.
// Rotating joints (types 2 and 8) are made from their angles and position
// and put under their parent; type 24 joints are left as they are; other
// joints are placed by their parent and their own matrix (the root also
// scaled by the model's scale, its position too unless `flag` is set).
// Each joint's skinning matrix is its world matrix times its offset (the
// root's is computed a second time for rotating roots).

#include "include/vu0.h"

struct _JNT_WK {
    float mat[3][4];               // +0x00
    sceVu0FVECTOR pos;             // +0x30
    sceVu0FMATRIX ofs;             // +0x40
    sceVu0FMATRIX m80;             // +0x80
    short ang[4];                  // +0xc0
    unsigned char _pad_c8[8];
    float (*pParent)[4];           // +0xd0
    unsigned char _pad_d4[0xe0 - 0xd4];
};

class classMODEL_BASE {
public:
    unsigned int mAttribute;           // +0x000
    unsigned int mAttribute_old;       // +0x004
    unsigned char _pad_8[8];
    float mDir_mat[3][4];              // +0x010
    float mPos_x;                      // +0x040
    float mPos_y;
    float mPos_z;
    float mPos_w;                      // +0x04c
    unsigned char _pad_50[0x60 - 0x50];
    short mDir_x;                      // +0x060
    short mDir_y;
    short mDir_z;
    short mDir_w;
    unsigned short mParts_num;         // +0x068
    unsigned short mJnt_num;           // +0x06a
    unsigned char * mpJnt_parent;      // +0x06c
    unsigned char * mpJnt_info;        // +0x070
    unsigned char _pad_74[0x80 - 0x74];
    _JNT_WK * mpJnt;                   // +0x080
    unsigned char _pad_84[0x90 - 0x84];
    float (*mpWmat)[4][4];             // +0x090
    unsigned char _pad_94[0x100 - 0x94];
    float mScale[4];                   // +0x100
    unsigned char _pad_110[0x164 - 0x110];
    float (*mpWnmat)[4][4];            // +0x164
    void update_matrix(unsigned int flag);
};

extern "C" void Vu0_make_matrix_XYZ_ntrans(void *, short *);
extern "C" void Vu0_make_matrix_XYZ(void *, short *);

#define SPR_MAT ((float (*)[4])0x70001ec0)

void classMODEL_BASE::update_matrix(unsigned int flag)
{
    int ctr;
    float (*pWmat)[4];
    _JNT_WK * pJnt;
    unsigned char * pInfo;

    if (mAttribute & 0x40) {
        return;
    }
    if (!(mAttribute & 0x8000)) {
        Vu0_make_matrix_XYZ_ntrans(mDir_mat, &mDir_x);
    }
    mPos_w = 1.0f;
    if (!mJnt_num) {
        return;
    }
    pInfo = mpJnt_info;
    pWmat = mpWmat[0];
    pJnt = mpJnt;
    if (*pInfo == 2 || *pInfo == 8) {
        Vu0_make_matrix_XYZ(pWmat, pJnt->ang);
        sceVu0CopyVector(pWmat[3], pJnt->pos);
        if (pJnt->pParent) {
            sceVu0MulMatrix(pWmat, pJnt->pParent, pWmat);
        }
        sceVu0MulMatrix(mpWnmat[0], pWmat, pJnt->ofs);
    } else if (*pInfo != 24) {
        sceVu0UnitMatrix(SPR_MAT);
        sceVu0ScaleVector(SPR_MAT[0], pJnt->mat[0], mScale[0]);
        sceVu0ScaleVector(SPR_MAT[1], pJnt->mat[1], mScale[1]);
        sceVu0ScaleVector(SPR_MAT[2], pJnt->mat[2], mScale[2]);
        if (!flag) {
            SPR_MAT[3][0] = pJnt->pos[0] * mScale[0];
            SPR_MAT[3][1] = pJnt->pos[1] * mScale[1];
            SPR_MAT[3][2] = pJnt->pos[2] * mScale[2];
        } else {
            SPR_MAT[3][0] = pJnt->pos[0];
            SPR_MAT[3][1] = pJnt->pos[1];
            SPR_MAT[3][2] = pJnt->pos[2];
        }
        sceVu0MulMatrix(pWmat, pJnt->pParent, SPR_MAT);
    }
    sceVu0MulMatrix(mpWnmat[0], pWmat, pJnt->ofs);
    for (ctr = 1; ctr < mJnt_num; ctr++) {
        pWmat = mpWmat[ctr];
        pJnt = &mpJnt[ctr];
        pInfo = &mpJnt_info[ctr];
        if (*pInfo == 2 || *pInfo == 8) {
            Vu0_make_matrix_XYZ(pWmat, pJnt->ang);
            Vu0CopyVectorMove(pWmat[3], pJnt->pos);
            if (pJnt->pParent) {
                sceVu0MulMatrix(pWmat, pJnt->pParent, pWmat);
            }
            sceVu0MulMatrix(mpWnmat[ctr], pWmat, pJnt->ofs);
        } else if (*pInfo != 24) {
            sceVu0MulMatrix(pWmat, pJnt->pParent, pJnt->mat);
            sceVu0MulMatrix(mpWnmat[ctr], pWmat, pJnt->ofs);
        }
    }
}

#endif
