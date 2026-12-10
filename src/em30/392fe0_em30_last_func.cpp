// Recovered from em30.cpp: em30_last_func at 0x392fe0, 368 bytes.
// end-of-frame ride and alert update

// Recovered from em30.cpp: em30_last_func at 0x392fe0, 368 bytes.
// End-of-frame update for em30.  While riding (the shared state's object
// set and its ride flag on), it follows the object's frame: it turns to keep
// its heading relative to the object, takes the object's matrix (with a
// 50-unit raise in its own frame) and adds the
// object's offset to its position, and counts down the ride timer.  On foot
// it clears the call flag when standing, and holds the alert timer at 20
// while the player is attacking (counting it down otherwise).

#ifndef RECOVERED_EM30_LAST_FUNC_CPP
#define RECOVERED_EM30_LAST_FUNC_CPP

#include "include/vu0.h"

class classOBJ {
public:
    unsigned char _pad_0[0xe0];
    char *me0;                  // +0xe0
};

struct EM30_STATE {
    unsigned char _pad_0[10];
    unsigned char mRide;        // +0xa
    unsigned char mAlert;       // +0xb
    unsigned char _pad_c[0xc];
    classOBJ *mpObj;            // +0x18
    unsigned char _pad_1c[1];
    unsigned char mCall;        // +0x1d
    short mRide_timer;          // +0x1e
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;   // +0x20
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x15];
    unsigned char m15;          // +0x15
    unsigned char _pad_16[0x60 - 0x16];
    sceVu0FVECTOR mMat[3];      // +0x60 (rows 0-2 of the world matrix)
    sceVu0FVECTOR mPos;         // +0x90 (row 3)
    unsigned char _pad_a0[0x12];
    short mDir_y;               // +0xb2
};

extern EM30_STATE *DAT_004b1f14 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" classPLAYER *get_pl_work_adr(void *, int, void *);
short Dir_get(float Pos_x, float Pos_z, float Tgt_x, float Tgt_z);
void Vu0_make_matrix_Y(float (*m)[4], short rot);

void em30_last_func(classEMNPC_CORE *pEm)
{
    static sceVu0FVECTOR offvec = { 0.0f, 50.0f, 0.0f, 0.0f };
    static sceVu0FVECTOR uvec = { 0.0f, 0.0f, 1.0f, 0.0f };
    sceVu0FVECTOR vec;
    sceVu0FMATRIX mat;
    short dir;
    classPLAYER *pPl;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (DAT_004b1f14->mRide != 0 && DAT_004b1f14->mpObj != 0) {
        sceVu0ApplyMatrix(vec, (float (*)[4])(DAT_004b1f14->mpObj->me0 + 512), uvec);
        dir = Dir_get(0.0f, 0.0f, vec[0], vec[2]);
        Vu0_make_matrix_Y(mat, (pEm->mDir_y - dir) & 0xfff);
        sceVu0CopyVector(mat[3], offvec);
        sceVu0MulMatrix((float (*)[4])pEm->mMat, (float (*)[4])(DAT_004b1f14->mpObj->me0 + 512), mat);
        sceVu0AddVector(pEm->mPos, pEm->mPos, (float *)(DAT_004b1f14->mpObj->me0 + 560));
        if (DAT_004b1f14->mRide_timer != 0)
            DAT_004b1f14->mRide_timer--;
    } else {
        if (pEm->m15 == 1)
            DAT_004b1f14->mCall = 0;
        if ((pPl->mCondition & 0x80000000UL) && !(pPl->mCondition & 0x200000000UL))
            DAT_004b1f14->mAlert = 20;
        else if (DAT_004b1f14->mAlert != 0)
            DAT_004b1f14->mAlert--;
    }
}

#endif
