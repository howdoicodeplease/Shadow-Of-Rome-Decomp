// Recovered from c_adj_scr_man.cpp: cube_inner_check at 0x144280, 344 bytes.
// group3 clean C

#ifndef RECOVERED_CUBE_INNER_CHECK_CPP
#define RECOVERED_CUBE_INNER_CHECK_CPP

#include "include/vu0.h"

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];        // +0x90
    float mOld_pos[4];    // +0xa0
};

int cube_inner_check(classCHARACTER *pChar, float (*mat)[4], float *rad0, float *rad1)
{
    sceVu0FMATRIX invmat;
    sceVu0FVECTOR vec0;

    sceVu0InversMatrix(invmat, mat);
    sceVu0ApplyMatrix(vec0, invmat, pChar->mPos);
    if (rad0[0] < vec0[0] && vec0[0] < rad1[0] &&
        rad0[1] < vec0[1] && vec0[1] < rad1[1] &&
        rad0[2] < vec0[2] && vec0[2] < rad1[2]) {
        return 1;
    }
    sceVu0ApplyMatrix(vec0, invmat, pChar->mOld_pos);
    if (rad0[0] < vec0[0] && vec0[0] < rad1[0] &&
        rad0[1] < vec0[1] && vec0[1] < rad1[1] &&
        rad0[2] < vec0[2] && vec0[2] < rad1[2]) {
        return 1;
    }
    return 0;
}

#endif
