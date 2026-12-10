// Recovered from wep_opt.cpp: Wp12_after_prog at 0x26ef20, 432 bytes.
// joint pointer before matrix pointer; parent matrix through pWmat_p

#ifndef RECOVERED_WP12_AFTER_PROG_CPP
#define RECOVERED_WP12_AFTER_PROG_CPP

#include "include/vu0.h"

struct _JNT_WK {
    sceVu0FMATRIX mMat; // +0x0
    sceVu0FMATRIX mLmat; // +0x40
    unsigned char _pad_80[0x50];
    sceVu0FMATRIX * mpParent_mat; // +0xd0
    unsigned char _pad_d4[2];
    unsigned short mFlag; // +0xd6
    unsigned char _pad_d8[8];
};

class classWEAPON {
public:
    unsigned char _pad_0[0xd0];
    _JNT_WK * mpJoint; // +0xd0
    unsigned char _pad_d4[12];
    sceVu0FMATRIX * mpWmat; // +0xe0
    unsigned char _pad_e4[208];
    sceVu0FMATRIX * mpWmat_p; // +0x1b4
    unsigned char _pad_1b8[479];
    signed char mParent_jnt_status; // +0x397
};

void Wp12_after_prog(classWEAPON * pWep)
{
    sceVu0FMATRIX * pWmat;
    sceVu0FMATRIX * pWmat_p;
    _JNT_WK * pJnt;
    int count0;

    if (pWep->mParent_jnt_status == 9) return;
    for (count0 = 0; count0 < 3; count0++) {
        pJnt = &pWep->mpJoint[count0];
        pWmat = &pWep->mpWmat[count0];
        sceVu0MulMatrix(*pWmat, *pJnt->mpParent_mat, pJnt->mMat);
    }
    sceVu0CopyVector(pWep->mpWmat[1][0], pWep->mpWmat[0][0]);
    sceVu0CopyVector(pWep->mpWmat[1][1], pWep->mpWmat[0][1]);
    sceVu0CopyVector(pWep->mpWmat[1][2], pWep->mpWmat[0][2]);
    for (count0 = 3; count0 < 9; count0++) {
        pJnt = &pWep->mpJoint[count0];
        pWmat = &pWep->mpWmat[count0];
        pWmat_p = pJnt->mpParent_mat;
        sceVu0SubVector((*pWmat)[2], (*pWmat)[3], (*pWmat_p)[3]);
        sceVu0Normalize((*pWmat)[2], (*pWmat)[2]);
        sceVu0OuterProduct((*pWmat)[0], (*pWmat)[1], (*pWmat)[2]);
        sceVu0Normalize((*pWmat)[0], (*pWmat)[0]);
        sceVu0OuterProduct((*pWmat)[1], (*pWmat)[2], (*pWmat)[0]);
        sceVu0Normalize((*pWmat)[1], (*pWmat)[1]);
    }
    for (count0 = 0; count0 < 9; count0++) {
        pJnt = &pWep->mpJoint[count0];
        pWmat = &pWep->mpWmat[count0];
        sceVu0MulMatrix(pWep->mpWmat_p[count0], *pWmat, pJnt->mLmat);
    }
}

#endif
