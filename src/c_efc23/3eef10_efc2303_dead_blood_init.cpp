// Recovered from c_efc23.cpp: efc2303_dead_blood_init at 0x3eef10, 728 bytes.

#ifndef RECOVERED_EFC2303_DEAD_BLOOD_INIT_CPP
#define RECOVERED_EFC2303_DEAD_BLOOD_INIT_CPP

// Recovered from c_efc23.cpp: classEFC23::efc2303_dead_blood_init at 0x3eef10, 728 bytes.
// Sets up a pool of blood under a dead character: random size, the first
// animation entry, a blend mode from the size class, the timers derived from
// it, and the floor point under the character's matrix. Without a floor the
// effect ends at once. Otherwise it faces the floor normal, sits 5 units above
// the floor, takes its colour (red and green swapped for the low-violence
// colours) and darkens it by how covered from light the position is.

#include "include/vu0.h"

class classCHARACTER;
class classEFFECT;
class classADJ_SCR_MAN;

class classEFC_COLOR {
public:
    void efc_col_set(classEFFECT *pEfc, unsigned int no, unsigned int flag);
};

class classLIGHT {
public:
    float get_cover_rate(float *pos);
};

class classEFC23 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char mRno0;            // +0x12
    unsigned char mRno1;            // +0x13
    unsigned char _pad_14[4];
    int *mpAnm_tbl;                 // +0x18
    int *mpAnm;                     // +0x1c
    unsigned char mCol[4];          // +0x20
    unsigned int mSize;             // +0x24
    short mAnm_cnt;                 // +0x28
    unsigned char mAnm_num;         // +0x2a
    unsigned char _pad_2b[0x1d];
    unsigned int mDir;              // +0x48
    unsigned short mScale;          // +0x4c
    unsigned char mTrans;           // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mOld_pos;         // +0x60
    unsigned char _pad_70[0x24];
    unsigned int mBlend;            // +0x94
    unsigned int mTimer0;           // +0x98
    unsigned int mTimer1;           // +0x9c
    int mFloor;                     // +0xa0

    void efc2303_dead_blood_init(classCHARACTER *pChar, unsigned char size);
};

extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, void *, void *);
extern "C" unsigned int Calc_vector_direction(float *);

extern int DAT_004ec270;
extern unsigned char DAT_00551403;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classEFC_COLOR DAT_00568f50;
extern classLIGHT DAT_00503b80;

void classEFC23::efc2303_dead_blood_init(classCHARACTER *pChar, unsigned char size)
{
    sceVu0FVECTOR temp_pos;
    sceVu0FVECTOR vec;
    float rate;
    unsigned char tmp;

    mStatus |= 0x147;
    *(unsigned int *)mCol = 0x70000023;
    mRno1 = 0;
    mSize = (DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5) & 0xfff0000;
    mRno0 = 1;
    mTrans = 2;
    mAnm_cnt = -10;
    mpAnm = mpAnm_tbl + mpAnm_tbl[2];
    mAnm_num = ((unsigned char *)mpAnm)[2];
    if (size == 1) {
        mBlend = 0x6000000;
    } else if (size == 2) {
        mBlend = 0x2000000;
    } else {
        mBlend = 0x4000000;
    }
    mTimer0 = mBlend * 2 / 180;
    mTimer1 = mTimer0 / 180;
    temp_pos[0] = 0.0f;
    temp_pos[1] = 5.0f;
    temp_pos[2] = 0.0f;
    temp_pos[3] = 1.0f;
    sceVu0ApplyMatrix(temp_pos, (float (*)[4])((char *)pChar + 96), temp_pos);
    mFloor = Adj_scr_floor_height_check(&DAT_004c8ad0, temp_pos, (void *)0x70000010, (void *)0x70000020);
    if (mFloor == 0) {
        mStatus |= 0x8000;
        return;
    }
    mDir = Calc_vector_direction((float *)0x70000020);
    mScale = ((unsigned short *)&mSize)[1];
    sceVu0ScaleVector(vec, (float *)0x70000020, 5.0f);
    Vu0AddVector(mPos, (float *)0x70000010, vec);
    sceVu0CopyVector(mOld_pos, mPos);
    DAT_00568f50.efc_col_set((classEFFECT *)this, 4, 0);
    if (DAT_00551403 & 0x20) {
        tmp = mCol[0];
        mCol[0] = mCol[1];
        mCol[1] = tmp;
    }
    rate = DAT_00503b80.get_cover_rate(mPos);
    mCol[0] = (int)(rate * Vu0IntToFloat(mCol[0]));
    mCol[1] = (int)(rate * Vu0IntToFloat(mCol[1]));
    mCol[2] = (int)(rate * Vu0IntToFloat(mCol[2]));
}

#endif
