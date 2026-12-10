// Recovered from calc.cpp: Cube_cross_check at 0x130fa0, 1184 bytes.
// Segment pos0-pos1 against a box placed by mat (half extents size): both ends go into box space and are clipped per axis, then either end inside the box grown by 0.01 is a hit; type 1 also needs y >= 0.

#ifndef RECOVERED_CUBE_CROSS_CHECK_CPP
#define RECOVERED_CUBE_CROSS_CHECK_CPP

#include "include/vu0.h"

#define CC_ABS(x) (((x) < 0.0f) ? -(x) : (x))

int Cube_cross_check(float (*mat)[4], float *size, float *pos0, float *pos1, int type)
{
    sceVu0FVECTOR tpos0;
    sceVu0FVECTOR tpos1;
    sceVu0FVECTOR vec0;
    sceVu0FVECTOR vec1;
    sceVu0FMATRIX invmat;
    float dis;
    int i;
    sceVu0FVECTOR asize = { 0.01f, 0.01f, 0.01f, 0.0f };

    sceVu0AddVector(asize, asize, size);
    sceVu0InversMatrix(invmat, mat);
    sceVu0ApplyMatrix(tpos0, invmat, pos0);
    sceVu0ApplyMatrix(tpos1, invmat, pos1);
    for (i = 0; i < 3; i++) {
        if (tpos0[i] < tpos1[i]) {
            Vu0CopyVector(vec0, tpos0);
            Vu0CopyVectorMove(vec1, tpos1);
        } else {
            Vu0CopyVectorMove(vec0, tpos1);
            Vu0CopyVectorMove(vec1, tpos0);
        }
        if (vec1[i] < -size[i] || !(vec0[i] <= size[i])) {
            return 0;
        }
        dis = vec1[i] - vec0[i];
        Vu0CopyVectorMove(tpos0, vec0);
        Vu0CopyVectorMove(tpos1, vec1);
        if (dis <= 0.0f) {
            continue;
        }
        if (vec0[i] < -size[i]) {
            sceVu0InterVector(tpos0, vec1, vec0, (-size[i] - vec0[i]) / dis);
        }
        if (!(vec1[i] <= size[i])) {
            sceVu0InterVector(tpos1, vec0, vec1, (vec1[i] - size[i]) / dis);
        }
    }
    if (!type) {
        if (CC_ABS(tpos0[0]) <= asize[0] && CC_ABS(tpos0[1]) <= asize[1] && CC_ABS(tpos0[2]) <= asize[2]) {
            return 1;
        }
        if (CC_ABS(tpos1[0]) <= asize[0] && CC_ABS(tpos1[1]) <= asize[1] && CC_ABS(tpos1[2]) <= asize[2]) {
            return 1;
        }
    } else {
        if (CC_ABS(tpos0[0]) <= asize[0] && !(tpos0[1] < 0.0f) && tpos0[1] <= asize[1] &&
            CC_ABS(tpos0[2]) <= asize[2]) {
            return 1;
        }
        if (CC_ABS(tpos1[0]) <= asize[0] && !(tpos1[1] < 0.0f) && tpos1[1] <= asize[1] &&
            CC_ABS(tpos1[2]) <= asize[2]) {
            return 1;
        }
    }
    return 0;
}

#endif
