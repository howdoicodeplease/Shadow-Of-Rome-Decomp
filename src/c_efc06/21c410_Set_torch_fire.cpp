// Recovered from c_efc06.cpp: Set_torch_fire at 0x21c410, 392 bytes.
// starts an EFC06 torch fire

// Recovered from c_efc06.cpp: Set_torch_fire at 0x21c410, 392 bytes.
// Starts an EFC06 torch fire on a weapon, which is both owner and weapon: material, wait and sequence
// bytes, a z offset and radius, one of 16 random sequences starting at
// seq2, and a y offset. Returns 0 when there is no weapon or no free effect.

#ifndef RECOVERED_SET_TORCH_FIRE_CPP
#define RECOVERED_SET_TORCH_FIRE_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWEAPON;
class classEFFECT;

class classEFC06 {
public:
    unsigned char _pad_0[0x10];
    unsigned short flag;            // +0x10
    unsigned char m12;              // +0x12
    unsigned char m13;              // +0x13
    unsigned char _pad_14[4];
    unsigned int *mpEfd;            // +0x18
    unsigned int *mpSeq;            // +0x1c
    unsigned int mRgba;             // +0x20
    unsigned short mRadius;         // +0x24
    unsigned short m26;             // +0x26
    short mZ_ofs;                   // +0x28
    unsigned char mWait;            // +0x2a
    unsigned char _pad_2b[0x15];
    classOBJ_MODEL *mpObj;          // +0x40
    void *mpWep;                    // +0x44
    unsigned char _pad_48[2];
    unsigned short m4A;             // +0x4a
    unsigned char _pad_4c[2];
    unsigned char m4E;              // +0x4e
    unsigned char _pad_4f[0x31];
    sceVu0FVECTOR mOfs;             // +0x80
    unsigned char _pad_90[4];
    float mY_ofs;                   // +0x94
    unsigned short m98;             // +0x98
    unsigned char _pad_9a[2];
    unsigned short m9C;             // +0x9c
    unsigned short m9E;             // +0x9e
    unsigned char mMat_no;          // +0xa0
    unsigned char mWait2;           // +0xa1
    unsigned char mSeq;             // +0xa2
};

class classEFC_SYS_COMMON {
public:
    classEFFECT *call(unsigned long req);
};

extern classEFC_SYS_COMMON DAT_004e7490;

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

unsigned int Set_torch_fire(float *ofs, classWEAPON *pPtr, unsigned char mat_no,
                            unsigned char wait, unsigned char seq, short z_ofs,
                            unsigned short radius, unsigned char seq2, float y_ofs)
{
    classEFC06 *pEfc;

    if (pPtr != 0 && (pEfc = (classEFC06 *)DAT_004e7490.call(0x60003)) != 0) {
        pEfc->m4A = 0;
        pEfc->mpWep = pPtr;
        pEfc->mpObj = (classOBJ_MODEL *)pPtr;
        pEfc->mMat_no = mat_no;
        pEfc->mWait2 = wait;
        pEfc->mSeq = seq;
        pEfc->mY_ofs = y_ofs;
        pEfc->m12 = 0;
        pEfc->m4E = 18;
        pEfc->flag |= 0x1f;
        pEfc->mpSeq = pEfc->mpEfd + (pEfc->mpEfd[seq2 + 2] + (RAND_STEP() & 0xf));
        pEfc->mWait = ((unsigned char *)pEfc->mpSeq)[2];
        pEfc->mRgba = 0x6f3d5bff;
        pEfc->m13 = 0;
        pEfc->m26 = 1;
        pEfc->mRadius = radius;
        pEfc->mZ_ofs = z_ofs;
        sceVu0CopyVector(pEfc->mOfs, ofs);
        pEfc->m9E = 1;
        pEfc->m98 = 0;
        pEfc->m9C = 33;
        return 1;
    }
    return 0;
}

#endif
