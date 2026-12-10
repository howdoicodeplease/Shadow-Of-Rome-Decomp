// Recovered from calc.cpp: Vu0_rot_trans_pers_NClip_Zofs at 0x132c60, 240 bytes.
// inline_miner clean C

// Vu0_rot_trans_pers_NClip_Zofs at 0x132c60, 240 bytes (calc.cpp).
// Perspective-projects v1 with the screen matrix, adds the z offset zofs,
// packs the result as an int4 GS vertex in v0 and returns 1 when the point
// is inside the clip volume of mtWc and in front of the camera.

#ifndef RECOVERED_VU0_ROT_TRANS_PERS_NCLIP_ZOFS_CPP
#define RECOVERED_VU0_ROT_TRANS_PERS_NCLIP_ZOFS_CPP

#include "include/vu0.h"

extern float DAT_004d3930[4][4];    // screen (perspective) matrix
extern float DAT_004d3a70[4][4];    // z offset matrix (row 2 used)
extern float DAT_00498b20[4];       // z clamp (z used)

int Vu0_rot_trans_pers_NClip_Zofs(int* v0, float* v1, float (*mtWc)[4], float* divw, int zofs)
{
    int result;

    result = Vu0RotTransPersClipZofs(v0, v1, mtWc, divw, zofs, DAT_004d3930, DAT_004d3a70, DAT_00498b20);
    if (v0[2] < 0)
        result |= 0x20;
    return (result & 0x3f) == 0;
}

#endif
