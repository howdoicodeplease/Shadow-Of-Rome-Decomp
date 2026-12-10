// Recovered from c_camera.cpp: set at 0x146f90, 1408 bytes.
// clean C; LOOK_AT macro with chained mVec[i] = vec[i] = ... stores; block-scoped locals per case

#ifndef RECOVERED_SET_CPP
#define RECOVERED_SET_CPP

// classCAMERA::set at 0x146f90 (c_camera.cpp)
// Rebuilds the camera from its stored values by type: 0, 3 and 4 derive the
// angles and distance from the position and target, 1 places the target
// from the position, 2 places the position from the target; then the view
// matrix is remade.

#ifndef RECOVERED_CAMERA_SET_CPP
#define RECOVERED_CAMERA_SET_CPP

#include "include/vu0.h"

class classCAMERA {
public:
    sceVu0FVECTOR mPos;             // +0x0
    sceVu0FVECTOR mTgt;             // +0x10
    short mDir_x;                   // +0x20
    short mDir_y;                   // +0x22
    short mDir_z;                   // +0x24
    unsigned short mType;           // +0x26
    unsigned char _pad_28[0x10];
    float mDist;                    // +0x38
    float mPrj;                     // +0x3c
    sceVu0FVECTOR mUp;              // +0x40
    sceVu0FVECTOR mVec;             // +0x50
    void set(unsigned short type);
    void make_view_mat();
    void make_view_matF();
};

extern sceVu0FVECTOR DAT_00428e70;
extern sceVu0FVECTOR DAT_00428e80;
extern sceVu0FVECTOR DAT_00428e90;
extern sceVu0FVECTOR DAT_00428ea0;

extern "C" float atan2f(float, float);
void Vu0_make_matrix_Y(float (*m)[4], short y);
void Vu0_make_matrix_XY(float (*m)[4], short x, short y);
float Vu0_vector_length(float *v);

#define PI 3.1415927f

#define LOOK_AT(vec, mat)                                             \
    mVec[0] = vec[0] = mTgt[0] - mPos[0];                             \
    mVec[1] = vec[1] = mTgt[1] - mPos[1];                             \
    mVec[2] = vec[2] = mTgt[2] - mPos[2];                             \
    mDir_y = (short)(2048.0f * -atan2f(vec[0], -vec[2]) / PI) & 0xfff;\
    Vu0_make_matrix_Y(mat, -mDir_y);                                  \
    sceVu0ApplyMatrix(vec, mat, mVec);                                \
    mDir_x = (short)(2048.0f * atan2f(vec[1], -vec[2]) / PI) & 0xfff; \
    mDist = Vu0_vector_length(mVec);                                  \
    sceVu0Normalize(mVec, mVec);                                      \
    Vu0_make_matrix_XY(mat, mDir_x, mDir_y);

void classCAMERA::set(unsigned short type)
{
    mType = type;
    switch (type) {
    case 0: {
        sceVu0FVECTOR vec;
        sceVu0FMATRIX mat;

        LOOK_AT(vec, mat)
        sceVu0ApplyMatrix(mUp, mat, DAT_00428e70);
        make_view_mat();
        break;
    }
    case 1: {
        sceVu0FMATRIX mat;

        DAT_00428e90[2] = -mDist;
        Vu0_make_matrix_XY(mat, mDir_x, mDir_y);
        sceVu0ApplyMatrix(mTgt, mat, DAT_00428e90);
        mTgt[0] += mPos[0];
        mTgt[1] += mPos[1];
        mTgt[2] += mPos[2];
        sceVu0ApplyMatrix(mVec, mat, DAT_00428e80);
        sceVu0ApplyMatrix(mUp, mat, DAT_00428e70);
        make_view_mat();
        break;
    }
    case 2: {
        sceVu0FMATRIX mat;

        DAT_00428ea0[2] = mDist;
        Vu0_make_matrix_XY(mat, mDir_x, mDir_y);
        sceVu0ApplyMatrix(mPos, mat, DAT_00428ea0);
        mPos[0] += mTgt[0];
        mPos[1] += mTgt[1];
        mPos[2] += mTgt[2];
        sceVu0ApplyMatrix(mVec, mat, DAT_00428e80);
        sceVu0ApplyMatrix(mUp, mat, DAT_00428e70);
        make_view_mat();
        break;
    }
    case 3: {
        sceVu0FVECTOR vec;
        sceVu0FMATRIX mat;

        LOOK_AT(vec, mat)
        make_view_mat();
        break;
    }
    case 4: {
        sceVu0FVECTOR vec;
        sceVu0FMATRIX mat;

        LOOK_AT(vec, mat)
        sceVu0ApplyMatrix(mUp, mat, DAT_00428e70);
        make_view_matF();
        break;
    }
    }
}

#endif

#endif
