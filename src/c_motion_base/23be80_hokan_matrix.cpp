// Recovered from c_motion_base.cpp: hokan_matrix at 0x23be80, 536 bytes.

#ifndef RECOVERED_HOKAN_MATRIX_CPP
#define RECOVERED_HOKAN_MATRIX_CPP

// Recovered from c_motion_base.cpp: classMOTION_BASE::hokan_matrix at 0x23be80, 536 bytes.
// Blends two rotation matrices: interpolates the two axes chosen by
// calc_axis_no and normalises them, rebuilds the third as their cross
// product, then rebuilds the remaining axis (chosen by main_axis_no and
// calc_axis_no) the same way so the result stays orthonormal. The
// translation row is interpolated and its w set to 1.

#include "include/vu0.h"

struct AXIS_TBL {
    unsigned int chg;
    unsigned int axis_0;
    unsigned int axis_1;
};

extern AXIS_TBL DAT_00458d60[];
extern unsigned int DAT_00458d90[][3];

extern "C" void sceVu0InterVectorXYZ(float *v0, float *v1, float *v2, float t);
extern "C" void sceVu0Normalize(float *v0, float *v1);
extern "C" void sceVu0OuterProduct(float *v0, float *v1, float *v2);

class classMOTION_BASE {
public:
    void hokan_matrix(void * pM0, void * pM1, void * pM2, float rate, unsigned int main_axis_no, unsigned int calc_axis_no);
};

#define m0 ((float (*)[4])pM0)
#define m1 ((float (*)[4])pM1)
#define m2 ((float (*)[4])pM2)

void classMOTION_BASE::hokan_matrix(void * pM0, void * pM1, void * pM2, float rate, unsigned int main_axis_no, unsigned int calc_axis_no)
{
    sceVu0FMATRIX mat;
    unsigned int axis_chg;
    unsigned int axis_0;
    unsigned int axis_1;
    unsigned int sub_axis_no;

    axis_chg = DAT_00458d60[calc_axis_no].chg;
    axis_0 = DAT_00458d60[calc_axis_no].axis_0;
    axis_1 = DAT_00458d60[calc_axis_no].axis_1;
    sceVu0InterVectorXYZ(mat[axis_0], m1[axis_0], m2[axis_0], rate);
    sceVu0InterVectorXYZ(mat[axis_1], m1[axis_1], m2[axis_1], rate);
    sceVu0Normalize(mat[axis_0], mat[axis_0]);
    sceVu0Normalize(mat[axis_1], mat[axis_1]);
    sceVu0OuterProduct(mat[axis_chg], mat[axis_0], mat[axis_1]);
    sceVu0Normalize(mat[axis_chg], mat[axis_chg]);
    sub_axis_no = DAT_00458d90[main_axis_no][calc_axis_no];
    axis_chg = DAT_00458d60[sub_axis_no].chg;
    axis_0 = DAT_00458d60[sub_axis_no].axis_0;
    axis_1 = DAT_00458d60[sub_axis_no].axis_1;
    sceVu0OuterProduct(mat[axis_chg], mat[axis_0], mat[axis_1]);
    sceVu0CopyVector(m0[0], mat[0]);
    sceVu0CopyVector(m0[1], mat[1]);
    sceVu0CopyVector(m0[2], mat[2]);
    sceVu0InterVectorXYZ(m0[3], m1[3], m2[3], rate);
    m0[3][3] = 1.0f;
}

#endif
