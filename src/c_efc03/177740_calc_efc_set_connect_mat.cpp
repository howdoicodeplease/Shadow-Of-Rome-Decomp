// Recovered from c_efc03.cpp: calc_efc_set_connect_mat at 0x177740, 228 bytes.

// Recovered from c_efc03.cpp: calc_efc_set_connect_mat at 0x177740, 228 bytes.
// For a connected effect (calc type 2 in bits 2-3), fetches the connection
// matrix by bits 0-1: the owner's bone matrix Mat_no, the owner's own world
// matrix, or a rotation matrix built from the owner's YXZ angles.

#ifndef RECOVERED_CALC_EFC_SET_CONNECT_MAT_CPP
#define RECOVERED_CALC_EFC_SET_CONNECT_MAT_CPP

#include "include/vu0.h"

class classMODEL {
public:
    sceVu0FMATRIX mWorld;            // +0x0
    unsigned char _pad_40[8];
    short mAng[4];              // +0x48
    unsigned char _pad_50[0xe0 - 0x50];
    sceVu0FMATRIX *mpBone_mat;       // +0xe0
};

class classEFFECT {
public:
    unsigned char _pad_0[64];
    classMODEL *mpOwner;        // +0x40
};

void Vu0_make_matrix_YXZ(float (*)[4], short *);

unsigned int calc_efc_set_connect_mat(classEFFECT *pEfc, unsigned char Mat_no,
                                      unsigned char Calc_flag, void *Mat)
{
    if (((Calc_flag >> 2) & 3) == 2) {
        switch (Calc_flag & 3) {
        case 1:
            sceVu0CopyMatrix((float (*)[4])Mat, pEfc->mpOwner->mpBone_mat[Mat_no]);
            return 1;
        case 2:
            sceVu0CopyMatrix((float (*)[4])Mat, pEfc->mpOwner->mWorld);
            return 1;
        case 3:
            Vu0_make_matrix_YXZ((float (*)[4])Mat, pEfc->mpOwner->mAng);
            return 1;
        }
    }
    return 0;
}

#endif
