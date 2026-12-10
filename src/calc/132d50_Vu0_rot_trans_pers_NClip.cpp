// Recovered from calc.cpp: Vu0_rot_trans_pers_NClip at 0x132d50, 188 bytes.
// inline_miner clean C

// Vu0_rot_trans_pers_NClip at 0x132d50, 188 bytes (calc.cpp).
// Perspective-projects v1 with the screen matrix, packs the result as an
// int4 GS vertex in v0 and returns 1 when the point is inside the clip
// volume of the world-clip matrix.
#ifndef RECOVERED_VU0_ROT_TRANS_PERS_NCLIP_CPP
#define RECOVERED_VU0_ROT_TRANS_PERS_NCLIP_CPP
#include "include/vu0.h"
extern float DAT_004d3930[4][4];    // screen (perspective) matrix
extern float DAT_004d38b0[4][4];    // world-clip matrix
extern float DAT_00498b10[4];       // z clamp (z used)
int Vu0_rot_trans_pers_NClip(int* v0, float* v1, float* divw)
{
    int result;
    result = Vu0RotTransPersClip(v0, v1, divw, DAT_004d3930, DAT_004d38b0, DAT_00498b10);
    return (result & 0x3f) == 0;
}
#endif
