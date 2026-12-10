// Recovered from c_motion_base.cpp: local_mat_change at 0x23afb0, 648 bytes.

#ifndef RECOVERED_LOCAL_MAT_CHANGE_CPP
#define RECOVERED_LOCAL_MAT_CHANGE_CPP

// Recovered from c_motion_base.cpp: classMOTION_BASE::local_mat_change at 0x23afb0, 648 bytes.
// Rebuilds a rotation matrix around a new direction for one of its axes.
// axis_area first limits the direction to one side on each axis (bits 0/1
// keep x at or below / at or above zero, bits 2/3 the same for y, bits 4/5
// for z). The new direction replaces axis change_axis_no and is normalised;
// the axis paired with change_axis_no and calc_axis_no is normalised too, and
// the other two axes are rebuilt with cross products so the matrix stays
// orthonormal.

#include "include/vu0.h"

class classMOTION_BASE {
public:
    void local_mat_change(float (*mat)[4], unsigned char change_axis_no, float * vec, unsigned char calc_axis_no, unsigned char axis_area);
};

extern unsigned int DAT_00458d90[3][3];
extern unsigned int DAT_00458d60[3][3];

void classMOTION_BASE::local_mat_change(float (*mat)[4], unsigned char change_axis_no, float * vec, unsigned char calc_axis_no, unsigned char axis_area)
{
    unsigned int sub_axis_no;

    if (axis_area & 0x3f) {
        if (axis_area & 1) {
            if (vec[0] > 0.0f) {
                vec[0] = 0.0f;
            }
        }
        if (axis_area & 2) {
            if (vec[0] < 0.0f) {
                vec[0] = 0.0f;
            }
        }
        if (axis_area & 4) {
            if (vec[1] > 0.0f) {
                vec[1] = 0.0f;
            }
        }
        if (axis_area & 8) {
            if (vec[1] < 0.0f) {
                vec[1] = 0.0f;
            }
        }
        if (axis_area & 0x10) {
            if (vec[2] > 0.0f) {
                vec[2] = 0.0f;
            }
        }
        if (axis_area & 0x20) {
            if (vec[2] < 0.0f) {
                vec[2] = 0.0f;
            }
        }
    }
    sub_axis_no = DAT_00458d90[change_axis_no][calc_axis_no];
    sceVu0CopyVector(mat[change_axis_no], vec);
    sceVu0Normalize(mat[change_axis_no], mat[change_axis_no]);
    sceVu0Normalize(mat[sub_axis_no], mat[sub_axis_no]);
    sceVu0OuterProduct(mat[DAT_00458d60[calc_axis_no][0]], mat[DAT_00458d60[calc_axis_no][1]],
                       mat[DAT_00458d60[calc_axis_no][2]]);
    sceVu0Normalize(mat[calc_axis_no], mat[calc_axis_no]);
    sceVu0OuterProduct(mat[DAT_00458d60[sub_axis_no][0]], mat[DAT_00458d60[sub_axis_no][1]],
                       mat[DAT_00458d60[sub_axis_no][2]]);
}

#endif
