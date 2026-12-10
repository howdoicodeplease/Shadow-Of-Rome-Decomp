// Recovered from c_character.cpp: ladder_fall_adjust at 0x1b6760, 276 bytes.
// group3 clean C

#ifndef RECOVERED_LADDER_FALL_ADJUST_CPP
#define RECOVERED_LADDER_FALL_ADJUST_CPP

#include "include/vu0.h"

class classADJ_SCR;
class classADJ_SCR_MAN;

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir;                    // +0xb2
    unsigned char _pad_b4[0x3b0 - 0xb4];
    unsigned char mAdj[16];        // +0x3b0
    void ladder_fall_adjust(void);
};

extern char DAT_004c8a60[];

extern "C" float rad_get(classADJ_SCR *, int);
extern "C" void Vu0_make_matrix_Y(sceVu0FMATRIX, short);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, float *, void *);

void classCHARACTER::ladder_fall_adjust(void)
{
    sceVu0FVECTOR vec;
    sceVu0FVECTOR vec2;
    sceVu0FVECTOR vec3;
    sceVu0FMATRIX m;

    vec[3] = 0.0f;
    vec[1] = 0.0f;
    vec[0] = 0.0f;
    vec[2] = rad_get((classADJ_SCR *)mAdj, 0) + 5.0f;
    Vu0_make_matrix_Y(m, mDir);
    sceVu0ApplyMatrix(vec, m, vec);
    sceVu0AddVector(vec2, mPos, vec);
    if (Adj_scr_line_check((classADJ_SCR_MAN *)DAT_004c8a60, 1, vec2, mPos, vec3, 0)) {
        sceVu0SubVector(mPos, vec3, vec);
    } else {
        vec[2] = -rad_get((classADJ_SCR *)mAdj, 0) / 2.0f;
        sceVu0ApplyMatrix(vec, m, vec);
        sceVu0AddVector(mPos, mPos, vec);
    }
    mPos[3] = 1.0f;
}

#endif
