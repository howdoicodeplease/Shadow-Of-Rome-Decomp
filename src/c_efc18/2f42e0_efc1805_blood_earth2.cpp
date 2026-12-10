// Recovered from c_efc18.cpp: efc1805_blood_earth2 at 0x2f42e0, 484 bytes.

#ifndef RECOVERED_EFC1805_BLOOD_EARTH2_CPP
#define RECOVERED_EFC1805_BLOOD_EARTH2_CPP

// Recovered from c_efc18.cpp: classEFC18::efc1805_blood_earth2 at 0x2f42e0, 484 bytes.
// Blood drop that falls to the ground. Step 0 spins and falls with gravity
// until it hits the floor, where it leaves a powder mark and ends. Step 1
// queues its mark, step 2 waits for the queue, step 3 fades the mark out at
// random frames and step 4 ends. The alpha follows the fade counter.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classQUEUE;
struct QUEUE;

struct EFC18_SPIN {
    unsigned short mSpin;
    unsigned char _pad_2[30];
};

class classEFC18 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x11];
    unsigned char mA;               // +0x23
    unsigned short mAng;            // +0x24
    unsigned char _pad_26[6];
    unsigned char mRno2;            // +0x2c
    unsigned char _pad_2d[0x23];
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mOld_pos;         // +0x60
    sceVu0FVECTOR mSpd;             // +0x70
    unsigned char _pad_80[0x10];
    int mTimer;                     // +0x90
    unsigned int mFade;             // +0x94
    unsigned char mQueue_flag[4];   // +0x98
    unsigned char _pad_9c[0x14];
    unsigned int mFlag;             // +0xb0

    void efc1805_blood_earth2(void);
};

extern EFC18_SPIN DAT_004664b8[];
extern float DAT_004e4834;
extern int DAT_004ec270;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classQUEUE DAT_004f57f0;
int Adj_scr_line_check(classADJ_SCR_MAN *pMan, unsigned int attr, float *pos0, float *pos1,
                       float (*cross)[4], float (*norm)[4]);
unsigned int Set_powder_mark(float *pos, float *norm);
QUEUE *Queue_set(classQUEUE *pQueue, unsigned char *pFlag);

#define SPR_VEC(n) ((float (*)[4])(0x70000000 + (n) * 16))

void classEFC18::efc1805_blood_earth2(void)
{
    volatile unsigned int sub;

    {
        float scale = DAT_004e4834;
        float f = Vu0IntToFloat(mTimer << 8);
        sub = Vu0FloatToInt(f * scale);
    }
    sceVu0CopyVector(mOld_pos, mPos);
    switch (mRno2) {
    case 0:
        mAng += DAT_004664b8[(mFlag >> 6) & 0x3f].mSpin;
        sceVu0AddVector(mPos, mPos, mSpd);
        mSpd[1] += -0.08f;
        if (Adj_scr_line_check(&DAT_004c8ad0, 11, mPos, mOld_pos, SPR_VEC(0), SPR_VEC(1))) {
            Set_powder_mark(*SPR_VEC(0), *SPR_VEC(1));
            mStatus |= 0x8000;
        }
        break;
    case 1:
        mRno2 = 2;
        mFade = (unsigned int)Queue_set(&DAT_004f57f0, mQueue_flag);
        *(unsigned int *)mQueue_flag = 0;
        break;
    case 2:
        if (*(unsigned int *)mQueue_flag) {
            mRno2 = 3;
        }
        break;
    case 3:
        if ((DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5) & 1) {
            if (mFade > sub) {
                mFade -= sub;
            } else {
                mRno2 = 4;
            }
        }
        break;
    case 4:
        mStatus |= 0x8000;
        break;
    }
    mA = mFade >> 8;
}

#endif
