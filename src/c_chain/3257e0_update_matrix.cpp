// Recovered from c_chain.cpp: update_matrix at 0x3257e0, 1196 bytes.
// Chain joint matrices from element positions, per axis type.

#ifndef RECOVERED_UPDATE_MATRIX_CPP
#define RECOVERED_UPDATE_MATRIX_CPP

// Recovered from c_chain.cpp: classCHAIN::update_matrix at 0x3257e0, 1196 bytes.
// Rebuilds the joint matrices of one chain group from its simulated element
// positions. For each element but the last, the direction to the next
// element (negated for the odd axis types) becomes the X, Y or Z axis of
// the joint, the other two axes are completed from the parent joint's
// matrix, the translation is the element position, and the joint's world
// normal matrix is refreshed from its local matrix.

#ifndef RECOVERED_CHAIN_UPDATE_MATRIX_CPP
#define RECOVERED_CHAIN_UPDATE_MATRIX_CPP

#include "include/vu0.h"

struct CHAIN_ELEMENT {
    unsigned char mNo;              // +0x0
};

struct CHAIN_GROUP_TBL {
    unsigned char mFlag;            // +0x0
    unsigned char mAxis;            // +0x1
    unsigned char _pad_2;
    unsigned char mElem_num;        // +0x3
    float mTip_ofs[3];              // +0x4
    unsigned char _pad_10[0x10];
    CHAIN_ELEMENT *mpElem[1];       // +0x20
};

struct CHAIN_ELEMENT_WORK {
    sceVu0FVECTOR mPos;             // +0x0
    unsigned char _pad_10[0x10];
};

struct _JNT_WK {
    unsigned char _pad_0[0x40];
    sceVu0FMATRIX mLmat;            // +0x40
    unsigned char _pad_80[0xd5 - 0x80];
    unsigned char mParent;          // +0xd5
    unsigned char _pad_d6[0xe0 - 0xd6];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x80];
    _JNT_WK *mpJnt;                 // +0x80
    unsigned char _pad_84[0xc];
    sceVu0FMATRIX *mpWmat;          // +0x90
    unsigned char _pad_94[0x164 - 0x94];
    sceVu0FMATRIX *mpWnmat;         // +0x164
};

class classCHAIN {
public:
    unsigned char _pad_0[0x40];
    CHAIN_ELEMENT_WORK mWork[64];   // +0x40
    void update_matrix(classMODEL_BASE *pMod, CHAIN_GROUP_TBL *ptbl);
};

static inline void Chain_mat_x(float (*m)[4], float *up, float *top, float *pos)
{
    sceVu0Normalize(m[0], top);
    sceVu0OuterProduct(m[1], up, m[0]);
    sceVu0Normalize(m[1], m[1]);
    sceVu0OuterProduct(m[2], m[0], m[1]);
    Vu0CopyVectorMoveI(m[3], pos);
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}

static inline void Chain_mat_y(float (*m)[4], float *up, float *top, float *pos)
{
    sceVu0Normalize(m[1], top);
    sceVu0OuterProduct(m[2], up, m[1]);
    sceVu0Normalize(m[2], m[2]);
    sceVu0OuterProduct(m[0], m[1], m[2]);
    Vu0CopyVectorMoveI(m[3], pos);
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}

static inline void Chain_mat_z(float (*m)[4], float *up, float *top, float *pos)
{
    sceVu0Normalize(m[2], top);
    sceVu0OuterProduct(m[1], m[2], up);
    sceVu0Normalize(m[1], m[1]);
    sceVu0OuterProduct(m[0], m[1], m[2]);
    Vu0CopyVectorMoveI(m[3], pos);
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}

void classCHAIN::update_matrix(classMODEL_BASE *pMod, CHAIN_GROUP_TBL *ptbl)
{
    sceVu0FVECTOR side_vec = { 1.0f, 1.0f, 1.0f, 0.0f };
    int i;
    unsigned int jnt_no;
    CHAIN_ELEMENT_WORK *eo;
    CHAIN_ELEMENT_WORK *ep;
    _JNT_WK *pjnt;
    sceVu0FVECTOR top_vec;

    for (i = 0; i < ptbl->mElem_num - 1; i++) {
        jnt_no = ptbl->mpElem[i]->mNo;
        eo = &mWork[jnt_no];
        ep = &mWork[ptbl->mpElem[i + 1]->mNo];
        pjnt = &pMod->mpJnt[jnt_no];
        sceVu0SubVector(top_vec, eo->mPos, ep->mPos);
        switch (ptbl->mAxis) {
        case 0:
            Chain_mat_x(pMod->mpWmat[jnt_no], pMod->mpWmat[pjnt->mParent][2], top_vec, eo->mPos);
            break;
        case 1:
            sceVu0ScaleVector(top_vec, top_vec, -1.0f);
            Chain_mat_x(pMod->mpWmat[jnt_no], pMod->mpWmat[pjnt->mParent][2], top_vec, eo->mPos);
            break;
        case 2:
            Chain_mat_y(pMod->mpWmat[jnt_no], pMod->mpWmat[pjnt->mParent][0], top_vec, eo->mPos);
            break;
        case 3:
            sceVu0ScaleVector(top_vec, top_vec, -1.0f);
            Chain_mat_y(pMod->mpWmat[jnt_no], pMod->mpWmat[pjnt->mParent][0], top_vec, eo->mPos);
            break;
        case 4:
            Chain_mat_z(pMod->mpWmat[jnt_no], pMod->mpWmat[pjnt->mParent][0], top_vec, eo->mPos);
            break;
        case 5:
            sceVu0ScaleVector(top_vec, top_vec, -1.0f);
            Chain_mat_z(pMod->mpWmat[jnt_no], pMod->mpWmat[pjnt->mParent][0], top_vec, eo->mPos);
            break;
        }
        sceVu0MulMatrix(pMod->mpWnmat[jnt_no], pMod->mpWmat[jnt_no], pjnt->mLmat);
    }
}

#endif

#endif
