// Recovered from quaternion.cpp: QuaternionToMatrix at 0x147640, 284 bytes.

// Recovered from quaternion.cpp: QuaternionToMatrix at 0x147640, 284 bytes.
// Builds a rotation matrix from quaternion q = (x, y, z, w), normalising by
// 2/|q|^2 (a zero quaternion gives the identity rotation part). The last
// row is (0, 0, 0, 1), stored from VU0 vf0.

#ifndef RECOVERED_QUATERNIONTOMATRIX_CPP
#define RECOVERED_QUATERNIONTOMATRIX_CPP

#include "include/vu0.h"

void QuaternionToMatrix(void *m, float *q)
{
    float (*mat)[4] = (float (*)[4])m;
    float norm;
    float qxx, qyy, qzz;
    float s;
    float xx, yy, zz;
    float xy, xz, yz;
    float wx, wy, wz;

    qxx = q[0] * q[0];
    qyy = q[1] * q[1];
    qzz = q[2] * q[2];
    norm = qxx + qyy + qzz + q[3] * q[3];
    if (norm > 0.0f) {
        s = 2.0f / norm;
    } else {
        s = 0.0f;
    }
    xx = qxx * s;
    yy = qyy * s;
    zz = qzz * s;
    xy = s * (q[0] * q[1]);
    xz = s * (q[0] * q[2]);
    yz = s * (q[1] * q[2]);
    wx = s * (q[3] * q[0]);
    wy = s * (q[3] * q[1]);
    wz = s * (q[3] * q[2]);

    mat[0][0] = 1.0f - (yy + zz);
    mat[0][1] = xy + wz;
    mat[0][2] = xz - wy;
    mat[0][3] = 0.0f;
    mat[1][0] = xy - wz;
    mat[1][1] = 1.0f - (xx + zz);
    mat[1][2] = yz + wx;
    mat[1][3] = 0.0f;
    mat[2][0] = xz + wy;
    mat[2][1] = yz - wx;
    mat[2][2] = 1.0f - (xx + yy);
    mat[2][3] = 0.0f;
    Vu0SetUnitRow3(mat);
}

#endif
