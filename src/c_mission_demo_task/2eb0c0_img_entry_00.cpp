// Recovered from c_mission_demo_task.cpp: img_entry_00 at 0x2eb0c0, 972 bytes.
// big10 clean C

#ifndef RECOVERED_IMG_ENTRY_00_CPP
#define RECOVERED_IMG_ENTRY_00_CPP

#include "include/vu0.h"

struct POLY_F4 {
    unsigned int mTag;              // +0x00
    unsigned int mAttr;             // +0x04
    unsigned int mRgba;             // +0x08
    unsigned int _pad_c;
    unsigned int mXy0;              // +0x10
    unsigned int mZ0;               // +0x14
    unsigned int mXy1;              // +0x18
    unsigned int mZ1;               // +0x1c
    unsigned int mXy2;              // +0x20
    unsigned int mZ2;               // +0x24
    unsigned int mXy3;              // +0x28
    unsigned int mZ3;               // +0x2c
};

class classPRIM_OT {
public:
    void entry(void *pPrim, unsigned int z);
};

struct IMG_Z_TBL {
    unsigned int mZ;
    unsigned int mOt;
};

class classMISSION_DEMO_IMAGE {
public:
    unsigned char mCut;             // +0x00
    unsigned char mStep;            // +0x01
    unsigned char mDisp;            // +0x02
    unsigned char mNo;              // +0x03
    short mRot;                     // +0x04
    unsigned char _pad_6[2];
    int mScroll;                    // +0x08
    int mScroll_y;                  // +0x0c
    short mU;                       // +0x10
    short mV;                       // +0x12
    unsigned short mW;              // +0x14
    unsigned short mH;              // +0x16
    unsigned short mAlpha;          // +0x18
    void img_entry_00(unsigned char);
};

void Clear_mem(unsigned int *, unsigned int *);
void Vu0_make_matrix_Z(float (*)[4], short);

extern POLY_F4 *DAT_004ecd3c;
extern IMG_Z_TBL DAT_004a0930[];
extern classPRIM_OT DAT_004f07f0;

#define XY(x, y) ((unsigned short)((x) + 0x7000) | ((unsigned short)(y) + 0x7900) << 16)

void classMISSION_DEMO_IMAGE::img_entry_00(unsigned char)
{
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
    unsigned short x2;
    unsigned short y2;
    unsigned short x3;
    unsigned short y3;
    unsigned int z;
    POLY_F4 *pPrim;
    sceVu0FVECTOR fv[4];
    sceVu0FMATRIX mat;

    Clear_mem((unsigned int *)fv[0], (unsigned int *)fv[4]);
    Vu0_make_matrix_Z(mat, mRot);
    mat[3][0] = mScroll;
    mat[3][2] = 0.0f;
    mat[3][1] = 0.0f;
    mat[3][3] = 1.0f;
    fv[0][0] = fv[2][0] = -mW >> 1;
    fv[1][0] = fv[3][0] = mW >> 1;
    fv[0][1] = fv[1][1] = mH;
    fv[0][3] = fv[1][3] = fv[2][3] = fv[3][3] = 1.0f;
    sceVu0ApplyMatrix(fv[0], mat, fv[0]);
    sceVu0ApplyMatrix(fv[1], mat, fv[1]);
    sceVu0ApplyMatrix(fv[2], mat, fv[2]);
    sceVu0ApplyMatrix(fv[3], mat, fv[3]);
    x0 = (unsigned int)fv[0][0];
    x1 = (unsigned int)fv[1][0];
    x2 = (unsigned int)fv[2][0];
    x3 = (unsigned int)fv[3][0];
    y0 = mScroll_y + ((int)fv[0][1] * 149 >> 8);
    y1 = mScroll_y + ((int)fv[1][1] * 149 >> 8);
    y2 = mScroll_y + ((int)fv[2][1] * 149 >> 8);
    y3 = mScroll_y + ((int)fv[3][1] * 149 >> 8);
    z = DAT_004a0930[mNo].mZ;
    pPrim = DAT_004ecd3c;
    pPrim->mTag = 0x80000000;
    pPrim->mAttr = 0x34200004;
    pPrim->mRgba = 0x80000000;
    pPrim->mXy0 = XY(x0, y0);
    pPrim->mZ0 = z;
    pPrim->mXy1 = XY(x1, y1);
    pPrim->mZ1 = z;
    pPrim->mXy2 = XY(x2, y2);
    pPrim->mZ2 = z;
    pPrim->mXy3 = XY(x3, y3);
    pPrim->mZ3 = z;
    DAT_004f07f0.entry(pPrim, DAT_004a0930[mNo].mOt);
    DAT_004ecd3c = pPrim + 1;
}

#endif
