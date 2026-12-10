// Recovered from area0c7.cpp: area0c7_update_matrix at 0x3defb0, 592 bytes.
// area0c7_update_matrix

#ifndef RECOVERED_AREA0C7_UPDATE_MATRIX_CPP
#define RECOVERED_AREA0C7_UPDATE_MATRIX_CPP

// Recovered from area0c7.cpp: area0c7_update_matrix at 0x3defb0, 592 bytes.
// Updates the world matrices of a ship model built from four pieces. Each
// piece's local matrix is made from its angles and turned about its pivot.
// The hull (ps0) sets its world matrix from that; the next two pieces
// (ps1, ps2) are placed on the hull, and the last (ps3) stands on its own.
// Each piece's world matrix is then copied to its second matrix pointer.

#include "include/vu0.h"

struct AREA0C7_SHIP {
    sceVu0FMATRIX mat;             // +0x00
    sceVu0FVECTOR pivot;           // +0x40
    unsigned char _pad_50[0x60 - 0x50];
    short ang[4];                  // +0x60
    float (*pWmat)[4];             // +0x68
    float (*pWmat2)[4];         // +0x6c
};

extern "C" void Vu0_make_matrix_XYZ_ntrans(void *, short *);

void area0c7_update_matrix(AREA0C7_SHIP * ps0, AREA0C7_SHIP * ps1, AREA0C7_SHIP * ps2, AREA0C7_SHIP * ps3)
{
    sceVu0FMATRIX mat;

    Vu0_make_matrix_XYZ_ntrans(ps0->mat, ps0->ang);
    sceVu0UnitMatrix(mat);
    mat[3][0] -= ps0->pivot[0];
    mat[3][1] -= ps0->pivot[1];
    mat[3][2] -= ps0->pivot[2];
    sceVu0MulMatrix(ps0->pWmat, ps0->mat, mat);
    sceVu0CopyMatrix(ps0->pWmat2, ps0->pWmat);

    Vu0_make_matrix_XYZ_ntrans(ps1->mat, ps1->ang);
    sceVu0UnitMatrix(mat);
    mat[3][0] -= ps1->pivot[0];
    mat[3][1] -= ps1->pivot[1];
    mat[3][2] -= ps1->pivot[2];
    sceVu0MulMatrix(mat, ps1->mat, mat);
    sceVu0MulMatrix(ps1->pWmat, mat, ps0->pWmat);
    sceVu0CopyMatrix(ps1->pWmat2, ps1->pWmat);

    Vu0_make_matrix_XYZ_ntrans(ps2->mat, ps2->ang);
    sceVu0UnitMatrix(mat);
    mat[3][0] -= ps2->pivot[0];
    mat[3][1] -= ps2->pivot[1];
    mat[3][2] -= ps2->pivot[2];
    sceVu0MulMatrix(mat, ps2->mat, mat);
    sceVu0MulMatrix(ps2->pWmat, mat, ps0->pWmat);
    sceVu0CopyMatrix(ps2->pWmat2, ps2->pWmat);

    Vu0_make_matrix_XYZ_ntrans(ps3->mat, ps3->ang);
    sceVu0UnitMatrix(mat);
    mat[3][0] -= ps3->pivot[0];
    mat[3][1] -= ps3->pivot[1];
    mat[3][2] -= ps3->pivot[2];
    sceVu0MulMatrix(ps3->pWmat, ps3->mat, mat);
    sceVu0CopyMatrix(ps3->pWmat2, ps3->pWmat);
}

#endif
