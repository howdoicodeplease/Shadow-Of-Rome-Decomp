// Recovered from area0c5.cpp: area0c5_main_ship at 0x398d20, 780 bytes.
// area0c5 ship bob/swing and pivot matrices

// Recovered from area0c5.cpp: area0c5_main_ship at 0x398d20, 780 bytes.
// area0c5_main_ship

#ifndef RECOVERED_AREA0C5_MAIN_SHIP_CPP
#define RECOVERED_AREA0C5_MAIN_SHIP_CPP

// Moves the area 0c5 ship. The hull (ps1) bobs about its pivot height and
// rolls while swinging; the second piece (ps2) follows the hull's height once
// it has settled, and both world matrices are rebuilt about their pivots.

#include "include/vu0.h"

struct AREA0C5_SHIP {
    sceVu0FMATRIX mat;             // +0x00
    sceVu0FVECTOR pivot;           // +0x40
    unsigned char _pad_50[4];
    float spd;                     // +0x54
    float swing;                   // +0x58
    float swing_w;                 // +0x5c
    short ang[4];                  // +0x60
    float (*pWmat)[4];             // +0x68
    float (*pWmat2)[4];            // +0x6c
};

struct AREA0C5_WORK {
    unsigned char mode;            // +0x0
    unsigned char _pad_1[3];
    AREA0C5_SHIP *pShip;           // +0x4
    unsigned int flag;             // +0x8
    short cnt;                     // +0xc
};

class classAREA {
public:
    unsigned char _pad_0[0x10];
    AREA0C5_WORK mWork;            // +0x10
};

extern float DAT_004232f0[];
inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }

extern "C" void Vu0_make_matrix_Z_ntrans(void *, short);
extern void area0c5_move_ship(classAREA *);

void area0c5_main_ship(classAREA * pArea)
{
    AREA0C5_WORK *pw = &pArea->mWork;
    AREA0C5_SHIP *ps1;
    AREA0C5_SHIP *ps2;
    sceVu0FMATRIX mat;

    if (pw->mode != 0) {
        ps1 = pw->pShip;
        ps2 = ps1 + 1;
        if (pw->mode == 1) {
            if (ps1->mat[3][1] >= ps1->pivot[1]) {
                ps1->spd -= 0.04f;
            } else {
                ps1->spd += 0.04f;
            }
            ps1->mat[3][1] += ps1->spd;
        }
        if (pw->flag & 1) {
            ps1->swing_w -= 0.7f;
            if (ps1->swing_w < 0.0f) {
                ps1->swing_w = 0.0f;
                pw->flag &= ~1;
            }
            ps1->swing = ps1->swing_w * SIN(pw->cnt++ << 4);
            if (pw->cnt >= 256) pw->cnt = 0;
            ps1->ang[2] = ps1->swing;
            Vu0_make_matrix_Z_ntrans(ps1->mat, ps1->ang[2]);
        }
        area0c5_move_ship(pArea);
        if (pw->flag & 4) {
            float d = ps1->mat[3][1] - ps1->pivot[1];
            d = d < 0.0f ? -d : d;
            if (d < 5.0f) {
                pw->flag |= 8;
                pw->flag &= ~4;
            }
        }
        if (pw->flag & 8) {
            ps2->mat[3][1] = ps2->pivot[1] + (ps1->pivot[1] - ps1->mat[3][1]);
        }
        sceVu0UnitMatrix(mat);
        mat[3][0] -= ps1->pivot[0];
        mat[3][1] -= ps1->pivot[1];
        mat[3][2] -= ps1->pivot[2];
        sceVu0MulMatrix(ps1->pWmat, ps1->mat, mat);
        sceVu0CopyMatrix(ps1->pWmat2, ps1->pWmat);
        sceVu0UnitMatrix(mat);
        mat[3][0] -= ps2->pivot[0];
        mat[3][1] -= ps2->pivot[1];
        mat[3][2] -= ps2->pivot[2];
        sceVu0MulMatrix(mat, ps2->mat, mat);
        sceVu0MulMatrix(ps2->pWmat, mat, ps1->pWmat);
        sceVu0CopyMatrix(ps2->pWmat2, ps2->pWmat);
    }
}

#endif
