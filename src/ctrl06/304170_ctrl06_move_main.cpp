// Recovered from ctrl06.cpp: ctrl06_move_main at 0x304170, 980 bytes.

#ifndef RECOVERED_CTRL06_MOVE_MAIN_CPP
#define RECOVERED_CTRL06_MOVE_MAIN_CPP

// Recovered from ctrl06.cpp: ctrl06_move_main at 0x304170, 980 bytes.
// Controller 06 fires a weapon-0b shot each time its timer runs out. The
// table entry gives the box the shot starts in, the base speed, and the
// base and random range of the next delay. The shot starts at a random point
// in the box, aims a little to the side of the controller's direction, and
// gets up to 10% extra speed.

#include "include/vu0.h"

class classWEAPON;

class classRANDOM {
public:
    unsigned int mt[624];           // +0x000
    unsigned int mti;               // +0x9c0
};

struct CTRL06_TBL {
    sceVu0FVECTOR mMin;             // +0x00
    sceVu0FVECTOR mMax;             // +0x10
    float mSpd;                     // +0x20
    unsigned short mWait;           // +0x24
    unsigned short mWait_rnd;       // +0x26
    unsigned char _pad_28[8];
};

struct CTRL06_FREE {
    CTRL06_TBL *mpTbl;              // +0x0
    unsigned short mTimer;          // +0x4
};

class classCTRL {
public:
    unsigned char _pad_0[0xb2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2fc];
    CTRL06_FREE mFree;              // +0x3b0
};

extern classRANDOM DAT_00544840;

extern "C" void next_table(classRANDOM *);
extern "C" classWEAPON * Wp0b_param_set(int, float *, short, short, float);

inline unsigned int rand_int(classRANDOM *pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return y;
}

inline float rand_float(classRANDOM *pRnd)
{
    return 2.3283064e-10f * rand_int(pRnd);
}

void ctrl06_move_main(classCTRL * pCtrl)
{
    CTRL06_FREE * pCf;
    sceVu0FVECTOR v0;
    short dir_y;

    pCf = &pCtrl->mFree;
    if (--pCf->mTimer == 0) {
        pCf->mTimer = pCf->mpTbl->mWait + rand_int(&DAT_00544840) % pCf->mpTbl->mWait_rnd;
        {
            sceVu0FVECTOR tmp;
            float r;
            float *min;
            Vu0SubVector(v0, pCf->mpTbl->mMax, pCf->mpTbl->mMin);
            r = rand_float(&DAT_00544840);
            min = pCf->mpTbl->mMin;
            sceVu0ScaleVector(tmp, v0, r);
            Vu0AddVector(v0, min, tmp);
        }
        dir_y = pCtrl->mDir_y + (rand_int(&DAT_00544840) & 0x1f);
        Wp0b_param_set(1, v0, (rand_int(&DAT_00544840) & 0xf) + 504, dir_y,
                       pCf->mpTbl->mSpd + pCf->mpTbl->mSpd * (0.1f * rand_float(&DAT_00544840)));
    }
}

#endif
