// Recovered from c_efc0d.cpp: efc0d01_cloud_piece at 0x1cfd20, 1568 bytes.
// efc0d01_cloud_piece

#ifndef RECOVERED_EFC0D01_CLOUD_PIECE_CPP
#define RECOVERED_EFC0D01_CLOUD_PIECE_CPP

// Recovered from efc0d.cpp: classEFC0D::efc0d01_cloud_piece at 0x1cfd20,
// 1568 bytes. One drifting cloud piece. The first step allocates its eight
// vertices and builds a quad from the current pattern's size scaled by a
// random radius, turned to the piece's heading; it then catches up on the
// frames it was spawned late. It fades in, drifts until it leaves the
// cloud's area (measured from the cloud's centre), and fades out. Every
// frame it moves by its speed, accelerates, and places the quad around its
// position.

#include "include/vu0.h"

class classHEAP;

struct EFC_PAT {
    unsigned char _pad_0[8];
    short w;                       // +0x08
    short h;                       // +0x0a
};

struct EFC0D_DATA {
    unsigned char _pad_0[0xc];
    unsigned short area_in;        // +0x0c
    unsigned short area_out;       // +0x0e
    unsigned short radius;         // +0x10
    unsigned char _pad_12[2];
    unsigned short pos_x;          // +0x14
    unsigned short pos_z;          // +0x16
};

class classEFC0D {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpPat_top;      // +0x18
    unsigned short * mpPat;        // +0x1c
    unsigned char _pad_20[3];
    unsigned char mA;              // +0x23
    unsigned char _pad_24[8];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    sceVu0FVECTOR * mpVertex;      // +0x38
    unsigned char _pad_3c[0x50 - 0x3c];
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos_old;        // +0x60
    sceVu0FVECTOR mSpd;            // +0x70
    sceVu0FVECTOR mAdd;            // +0x80
    EFC0D_DATA * mpData;           // +0x90
    unsigned char _pad_94[0x9a - 0x94];
    unsigned short mIn_flag;       // +0x9a
    unsigned short mAngle;         // +0x9c
    unsigned short mDelay;         // +0x9e
    void efc0d01_cloud_piece(void);
};

extern classHEAP DAT_004bd6c0;

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" float Vu0_vector_length(float *);

// Pseudo-random seed of the area effects.
extern unsigned int DAT_004ec278;
#define RAND_STEP_AREA() (DAT_004ec278 = \
    ((DAT_004ec278 << 1) + (DAT_004ec278 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR ((sceVu0FVECTOR *)0x70000000)
#define SPR_ROT ((float (*)[4])0x70000200)

void classEFC0D::efc0d01_cloud_piece(void)
{
    unsigned int radius;
    unsigned int ctr;
    int w;
    int h;
    sceVu0FVECTOR * pFv;
    EFC_PAT * pPat;
    float length;
    sceVu0FVECTOR spd;
    sceVu0FVECTOR add;

    switch (mRno0) {
    case 0:
        if (!(mpVertex = (sceVu0FVECTOR *)malloc(&DAT_004bd6c0, 128, 16))) {
            mStatus |= 0x8000;
            return;
        }
        {
            unsigned int r = RAND_STEP_AREA();
            radius = mpData->radius;
            radius += radius & r;
        }
        pPat = (EFC_PAT *)((unsigned char *)(mpPat_top + mpPat_top[1]) + *mpPat * 12);
        w = (pPat->w * radius) >> 13;
        h = (pPat->h * radius) >> 13;
        Vu0SetVectorXYZ1(SPR[0], -w, 0.0f, -h);
        Vu0SetVectorXYZ1(SPR[1], w, 0.0f, -h);
        Vu0SetVectorXYZ1(SPR[2], -w, 0.0f, h);
        Vu0SetVectorXYZ1(SPR[3], w, 0.0f, h);
        SPR[0][3] = SPR[1][3] = SPR[2][3] = SPR[3][3] = 0.0f;
        Vu0_make_matrix_Y(SPR_ROT, mAngle);
        pFv = mpVertex + 4;
        for (ctr = 0; ctr < 4; ctr++) {
            sceVu0ApplyMatrix(pFv[ctr], SPR_ROT, (float *)(0x70000000 + ctr * 16));
        }
        sceVu0CopyVector(mPos_old, mPos);
        mSpd[3] = mAdd[3] = 0.0f;
        mRno0++;
        if (mDelay - 1 >= 128) {
            mA = 128;
        } else {
            mA = mDelay - 1;
        }
        sceVu0CopyVector(mPos_old, mPos);
        sceVu0ScaleVector(spd, mSpd, mDelay - 1);
        Vu0AddVector(mPos, mPos, spd);
        mPos[3] = 1.0f;
        sceVu0ScaleVector(add, mAdd, mDelay - 1);
        Vu0AddVector(mSpd, mSpd, add);
        mSpd[3] = 0.0f;
        mPos[3] = 1.0f;
        mDelay = 1;
    case 1:
        if (++mA >= 128) {
            mA = 128;
            mRno0++;
        }
        break;
    case 2:
        SPR[0][0] = mPos[0] - (float)(unsigned int)mpData->pos_x;
        SPR[0][1] = 0.0f;
        SPR[0][2] = mPos[2] - (float)(unsigned int)mpData->pos_z;
        SPR[0][3] = mPos[3];
        length = Vu0_vector_length(SPR[0]);
        if (length >= (float)(unsigned int)mpData->area_out) {
            if (mIn_flag) {
                mRno0++;
            } else if (length > (float)(unsigned int)mpData->area_in) {
                mRno0++;
            }
        } else {
            mIn_flag = 1;
        }
        break;
    case 3:
        if (--mA == 0) {
            mStatus |= 0x8000;
        }
        break;
    }
    sceVu0CopyVector(mPos_old, mPos);
    Vu0AddVector(mPos, mPos, mSpd);
    Vu0AddVector(mSpd, mSpd, mAdd);
    mPos[3] = 1.0f;
    for (ctr = 0; ctr < 4; ctr++) {
        Vu0AddVector(mpVertex[ctr], mPos, (float *)mpVertex[ctr] + 16);
    }
}

#endif
