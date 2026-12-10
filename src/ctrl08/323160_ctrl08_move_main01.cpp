// Recovered from ctrl08.cpp: ctrl08_move_main01 at 0x323160, 684 bytes.
// ctrl08_move_main01

#ifndef RECOVERED_CTRL08_MOVE_MAIN01_CPP
#define RECOVERED_CTRL08_MOVE_MAIN01_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classPLAYER;
class classWORK_MAN;

struct HIT_WORK {
    unsigned char _pad_0[0x14];
    float mRadius;                 // +0x14
};

class classHIT {
public:
    unsigned char _pad_0[4];
};

class classCTRL {
public:
    unsigned char _pad_0[0xc];
    int mWork_unq_id;              // +0x0c
    unsigned char _pad_10[5];
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char mFree0;          // +0x18
    unsigned char _pad_19[7];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x270 - 0xa0];
    short mTimer0;                 // +0x270
    short mTimer1;                 // +0x272
    unsigned char _pad_274[0x384 - 0x274];
    classHIT mHit;                 // +0x384
    unsigned char _pad_388[0x3b0 - 0x388];
    int mFree[32];                 // +0x3b0
};

extern classWORK_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern unsigned char DAT_004be318;
extern unsigned int DAT_004ecd34;
extern float * DAT_00507e20;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" float Fpu_distance(float *, float *);
extern "C" void Se_kill(unsigned int, void *);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);

void ctrl08_move_main01(classCTRL * pCtrl)
{
    classPLAYER * pPl;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR is_pos;
    float dist;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pCtrl->mRno2) {
    case 0:
        if (++pCtrl->mFree0 >= 4) {
            pCtrl->mRno2++;
        }
        get_hit_work_adr(&pCtrl->mHit, 0)->mRadius = pCtrl->mFree0 * (pCtrl->mTimer0 * 80 / 100) / 4;
    case 1:
        if (DAT_004be318 != 2) {
            sceVu0CopyVector(pos, pCtrl->mPos);
            pos[3] = 1.0f;
            dist = Fpu_distance(DAT_00507e20, pos);
            if (!(dist <= 1500.0f)) {
                Se_kill(0x5c00600, pCtrl);
                pCtrl->mFree[1] = 1;
            } else if (!--pCtrl->mFree[1]) {
                pCtrl->mFree[1] = pCtrl->mFree[0];
                se_call(0x5c00600, pCtrl, pos, 0, 0, 0);
            } else {
                se_call(0x5c00600, pCtrl, pos, 4, 0, 0);
            }
        }
        unsigned int frame = DAT_004ecd34;
        if ((pCtrl->mWork_unq_id & 0x1f) == (frame & 0x1f)) {
            sceVu0CopyVector(pos, pCtrl->mPos);
            pos[1] += 50.0f;
            if (!Adj_scr_floor_height_check(&DAT_004c8a60, pos, is_pos, 0)) {
                pCtrl->mTimer1 = 0;
            } else if (!(pCtrl->mPos[1] - is_pos[1] <= 30.0f)) {
                pCtrl->mTimer1 = 0;
            } else {
                pCtrl->mPos[1] = is_pos[1];
            }
        }
        if (pCtrl->mTimer1) {
            if (pCtrl->mTimer1 > 0) {
                pCtrl->mTimer1--;
            }
            pCtrl->mCondition |= 0x20000000000UL;
        } else {
            pCtrl->mRno1 = 3;
            pCtrl->mRno2 = 0;
            pCtrl->mRno3 = 0;
        }
        break;
    }
}

#endif
