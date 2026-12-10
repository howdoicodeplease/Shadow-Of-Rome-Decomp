// Recovered from area0c9.cpp: area0c9_update_matrix at 0x3dde20, 384 bytes.
// area0c9_update_matrix

// Recovered from area0c9.cpp: area0c9_update_matrix at 0x3dde20, 384
// bytes. Updates the world matrices of a ship built from three pieces. Each
// piece's local matrix is made from its angles and turned about its pivot;
// the hull sets its world matrix from that and the other two pieces are
// placed on the hull. Each world matrix is copied to the piece's second
// matrix pointer, when it has one (the hull always does).

#ifndef RECOVERED_AREA0C9_UPDATE_MATRIX_CPP
#define RECOVERED_AREA0C9_UPDATE_MATRIX_CPP

#include "include/vu0.h"

struct AREA0C9_SHIP {
    float mMat[4][4];   // +0x00
    float m40;          // +0x40
    float m44;          // +0x44
    float m48;          // +0x48
    unsigned char _pad_4c[0x60 - 0x4c];
    short m60;          // +0x60
    short m62;          // +0x62
    short m64;          // +0x64
    unsigned char _pad_66[0x68 - 0x66];
    unsigned int m68;   // +0x68
    unsigned int m6c;   // +0x6c
};

struct AREA0C9_HEAP {
    AREA0C9_SHIP mShip[3];
};

extern "C" void Vu0_make_matrix_XYZ_ntrans(void *, short *);

void area0c9_update_matrix(AREA0C9_HEAP * ph)
{
    AREA0C9_SHIP * ps0 = &ph->mShip[0];
    AREA0C9_SHIP * ps;
    sceVu0FMATRIX mat;
    int i;

    Vu0_make_matrix_XYZ_ntrans(ps0, &ps0->m60);
    sceVu0UnitMatrix(mat);
    mat[3][0] = mat[3][0] - ps0->m40;
    mat[3][1] = mat[3][1] - ps0->m44;
    mat[3][2] = mat[3][2] - ps0->m48;
    sceVu0MulMatrix((float (*)[4])ps0->m68, (float (*)[4])ps0, mat);
    sceVu0CopyMatrix((float (*)[4])ps0->m6c, (float (*)[4])ps0->m68);

    for (i = 1; i < 3; i++) {
        ps = &ph->mShip[i];
        Vu0_make_matrix_XYZ_ntrans(ps, &ps->m60);
        sceVu0UnitMatrix(mat);
        mat[3][0] = mat[3][0] - ps->m40;
        mat[3][1] = mat[3][1] - ps->m44;
        mat[3][2] = mat[3][2] - ps->m48;
        sceVu0MulMatrix(mat, (float (*)[4])ps, mat);
        sceVu0MulMatrix((float (*)[4])ps->m68, mat,
                        (float (*)[4])ph->mShip[0].m68);
        if (ps->m6c != 0) {
            Vu0CopyMatrixMove((float (*)[4])ps->m6c,
                              (float (*)[4])ps->m68);
        }
    }
}

#endif
