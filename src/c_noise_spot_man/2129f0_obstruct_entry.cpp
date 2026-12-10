// Recovered from c_noise_spot_man.cpp: obstruct_entry at 0x2129f0, 368 bytes.
// obstruct entry

// Recovered from c_noise_spot_man.cpp: classNOISE_SPOT_MAN::obstruct_entry
// at 0x2129f0, 368 bytes.
// Loads the sound-obstruction boxes from a file: for each 48-byte record it
// allocates a work entry, appends it to the obstruction list, copies the
// box centre (w = 1) and half sizes (made positive), the record's height
// value, and builds the box matrix from its Y rotation and centre.

#ifndef RECOVERED_OBSTRUCT_ENTRY_CPP
#define RECOVERED_OBSTRUCT_ENTRY_CPP

#include "include/vu0.h"

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

struct NOISE_OBSTRUCT_FILE_HEAD {
    unsigned char _pad_0[4];
    int mNum;                       // +0x4
    unsigned char _pad_8[8];
};

struct NOISE_OBSTRUCT_FILE_BODY {
    sceVu0FVECTOR mPos;             // +0x0
    sceVu0FVECTOR mRad;             // +0x10
    float mHeight;                  // +0x20
    short mDir;                     // +0x24
    unsigned char _pad_26[0xa];
};

struct NOISE_OBSTRUCT_WORK {
    sceVu0FVECTOR mPos;             // +0x0
    sceVu0FVECTOR mRad;             // +0x10
    sceVu0FMATRIX mMat;             // +0x20
    float mHeight;                  // +0x60
    unsigned char _pad_64[4];
    NOISE_OBSTRUCT_WORK *mpPrev;    // +0x68
    NOISE_OBSTRUCT_WORK *mpNext;    // +0x6c
};

class classNOISE_SPOT_MAN {
public:
    void *mpSpot_work_tag;          // +0x0
    void *mpSpot_work_last;         // +0x4
    NOISE_OBSTRUCT_WORK *mpObstruct_work_tag;  // +0x8
    NOISE_OBSTRUCT_WORK *mpObstruct_work_last; // +0xc

    NOISE_OBSTRUCT_WORK *obstruct_work_get(void);
    int obstruct_entry(signed char *pFile_adr);
};

extern classHEAP DAT_004bd6c0;

void Vu0_make_matrix_Y(float (*m)[4], short ang);

inline NOISE_OBSTRUCT_WORK *classNOISE_SPOT_MAN::obstruct_work_get(void)
{
    NOISE_OBSTRUCT_WORK *pWork = (NOISE_OBSTRUCT_WORK *)DAT_004bd6c0.malloc(sizeof(NOISE_OBSTRUCT_WORK), 16);

    if (pWork != 0) {
        pWork->mpPrev = 0;
        pWork->mpNext = 0;
        pWork->mHeight = 0.0f;
        if (mpObstruct_work_last == 0) {
            mpObstruct_work_tag = pWork;
        } else {
            mpObstruct_work_last->mpNext = pWork;
        }
        pWork->mpPrev = mpObstruct_work_last;
        mpObstruct_work_last = pWork;
    }
    return pWork;
}

int classNOISE_SPOT_MAN::obstruct_entry(signed char *pFile_adr)
{
    NOISE_OBSTRUCT_FILE_HEAD *pHead = (NOISE_OBSTRUCT_FILE_HEAD *)pFile_adr;
    NOISE_OBSTRUCT_FILE_BODY *pBody = (NOISE_OBSTRUCT_FILE_BODY *)(pHead + 1);
    NOISE_OBSTRUCT_WORK *pWork;
    int i;
    int j;

    for (i = 0; i < pHead->mNum; i++, pBody++) {
        pWork = obstruct_work_get();
        if (pWork != 0) {
            sceVu0CopyVector(pWork->mPos, pBody->mPos);
            pWork->mPos[3] = 1.0f;
            Vu0CopyVectorMove(pWork->mRad, pBody->mRad);
            for (j = 0; j < 4; j++) {
                pWork->mRad[j] = (pWork->mRad[j] < 0.0f) ? -pWork->mRad[j] : pWork->mRad[j];
            }
            pWork->mHeight = pBody->mHeight;
            Vu0_make_matrix_Y(pWork->mMat, pBody->mDir);
            sceVu0TransMatrix(pWork->mMat, pWork->mMat, pWork->mPos);
        }
    }
    return 1;
}

#endif
