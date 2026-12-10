// Recovered from c_efc05.cpp: efc0506_blood_mouth at 0x197660, 844 bytes.

// Recovered from c_efc05.cpp: classEFC05::efc0506_blood_mouth at 0x197660, 844 bytes.
// Blood spray from the mouth. When blood is enabled it spawns ten drops
// at the character's mouth joint (5 units in front of it), each with a
// random tint, size and spray direction, falling at -1 per frame. After
// three calls the effect ends.

#ifndef RECOVERED_EFC0506_BLOOD_MOUTH_CPP
#define RECOVERED_EFC0506_BLOOD_MOUTH_CPP

#include "include/vu0.h"

class classCHARACTER {
public:
    unsigned char _pad_0[0xe0];
    sceVu0FMATRIX *mpJnt_mtx;       // +0xe0
};

struct EFC_ANIM_HEAD {
    int pad0[3];
    int mTop[2];
};

class classEFC05 {
public:
    unsigned char _pad_0[3];
    unsigned char mType0;           // +0x3
    unsigned int m4;                // +0x4
    unsigned char _pad_8[8];
    unsigned short mStatus;         // +0x10
    unsigned char mRno0;            // +0x12
    unsigned char mRno1;            // +0x13
    unsigned char _pad_14[4];
    EFC_ANIM_HEAD *mpAnim;          // +0x18
    unsigned char *mpAnim_data;     // +0x1c
    unsigned char mCol[4];          // +0x20
    unsigned short mSize;           // +0x24
    unsigned char _pad_26[2];
    short mSpd;                     // +0x28
    unsigned char mAnim_cnt;        // +0x2a
    unsigned char _pad_2b[5];
    void *mpMove;                   // +0x30
    unsigned char _pad_34[0x1a];
    unsigned char mType;            // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    sceVu0FVECTOR mVec;             // +0x70
    sceVu0FVECTOR mSpd_vec;         // +0x80
    classCHARACTER *mpChar;         // +0x90
    unsigned char _pad_94[4];
    unsigned int mFlag;             // +0x98
    int mCnt;                       // +0x9c

    void efc0506_blood_mouth(void);
};

extern unsigned int DAT_004bd2f4;
extern float DAT_004272f0[64];
extern unsigned int DAT_004ec270;
extern unsigned char DAT_004e7490[];
extern unsigned char DAT_00198400[];
extern "C" classEFC05 * call(void *, unsigned long);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classEFC05::efc0506_blood_mouth(void)
{
    unsigned char cnt;
    classEFC05 * pEfc;
    classCHARACTER * pChar;
    unsigned int flag;
    float * pFrnd = DAT_004272f0;

    if (DAT_004bd2f4 & 0x2000) {
        pChar = mpChar;
        flag = mFlag;
        for (cnt = 0; cnt < 10; cnt++) {
            if ((pEfc = call(DAT_004e7490, ((unsigned long)m4 & 0xffffffffUL) << 32)) != 0) {
                pEfc->mpMove = DAT_00198400;
                pEfc->mType0 = 6;
                pEfc->mRno0 = 1;
                pEfc->mType = 3;
                pEfc->mStatus |= 0x1f;
                pEfc->mpAnim_data = (unsigned char *)((int *)pEfc->mpAnim + pEfc->mpAnim->mTop[0]);
                pEfc->mAnim_cnt = pEfc->mpAnim_data[2];
                *(unsigned int *)pEfc->mCol = 0x1a00006a;
                pEfc->mCol[3] += RAND_STEP() & 0xf;
                pEfc->mRno1 = 0;
                pEfc->mSize = (RAND_STEP() & 0xff) + 4095;
                pEfc->mSpd = -10;
                ((float *)0x70000000)[0] = 0.0f;
                ((float *)0x70000000)[1] = 0.0f;
                ((float *)0x70000000)[2] = 5.0f;
                ((float *)0x70000000)[3] = 1.0f;
                sceVu0ApplyMatrix(pEfc->mPos, pChar->mpJnt_mtx[(flag & 0xff00) >> 8], (float *)0x70000000);
                Vu0CopyVector(pEfc->mPos_old, pEfc->mPos);
                pEfc->mVec[0] = 2.0f * (pFrnd[RAND_STEP() & 0x3f] - 0.5f);
                pEfc->mVec[1] = 5.0f * pFrnd[RAND_STEP() & 0x3f];
                pEfc->mVec[2] = 5.0f * pFrnd[RAND_STEP() & 0x3f];
                sceVu0ApplyMatrix(pEfc->mVec, pChar->mpJnt_mtx[(flag & 0xff00) >> 8], pEfc->mVec);
                sceVu0ScaleVector(pEfc->mSpd_vec, pEfc->mVec, -0.01f);
                pEfc->mSpd_vec[1] = -1.0f;
            }
        }
        if (++mCnt == 3) {
            mStatus |= 0x8000;
        }
    }
}

#endif
