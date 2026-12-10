// Recovered from ctrl1c.cpp: ctrl1c_move_main00 at 0x38ac30, 632 bytes.
// ctrl1c_move_main00

#ifndef RECOVERED_CTRL1C_MOVE_MAIN00_CPP
#define RECOVERED_CTRL1C_MOVE_MAIN00_CPP

// Recovered from ctrl1c.cpp: ctrl1c_move_main00 at 0x38ac30, 632 bytes. A
// falling hit controller (a dropped pot of oil). For its first four frames
// its hit radius grows to its size. It falls with growing speed; once it
// reaches the floor (or the floor up to 20 units above it) it lands,
// spreads oil on the ground sized by its size and moves on to state 2.
// While falling, for up to 120 frames, its first hit is kept active with
// its damage and the other two are off; then it moves on to state 3.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classOBJ_MODEL;

struct HIT_WORK {
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0x14 - 1];
    float mRadius;                 // +0x14
    unsigned char _pad_18[0x68 - 0x18];
    short m68;                     // +0x68
    unsigned char _pad_6a[0x70 - 0x6a];
    unsigned long mAttr;           // +0x70
    unsigned char _pad_78[0x80 - 0x78];
    unsigned char m80;             // +0x80
    unsigned char _pad_81[0xa8 - 0x81];
    short mA8;                     // +0xa8
};

class classHIT {
public:
    unsigned char _pad_0[4];
};

class classCTRL {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x244 - 0xa0];
    float m244;                    // +0x244
    unsigned char _pad_248[0x270 - 0x248];
    short mTimer0;                 // +0x270
    short mTimer1;                 // +0x272
    unsigned char _pad_274[0x384 - 0x274];
    classHIT mHit;                 // +0x384
    unsigned char _pad_388[0x3b0 - 0x388];
    int mFree[32];                 // +0x3b0
};

extern classADJ_SCR_MAN DAT_004c8a60;

extern "C" void prepare(classHIT *);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void Pos_set(classOBJ_MODEL *, float, float, float);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);
extern "C" unsigned int Set_ground_oil(classOBJ_MODEL *, float *, unsigned short, unsigned char);

void ctrl1c_move_main00(classCTRL * pCtrl)
{
    HIT_WORK * pHit;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;

    prepare(&pCtrl->mHit);
    pHit = get_hit_work_adr(&pCtrl->mHit, 0);
    switch (pCtrl->mRno2) {
    case 0:
        if (++pCtrl->mFree[0] >= 4) {
            pCtrl->mRno2++;
        }
        get_hit_work_adr(&pCtrl->mHit, 0)->mRadius = pCtrl->mTimer0 * pCtrl->mFree[0] / 4;
    case 1:
        Pos_set((classOBJ_MODEL *)pCtrl, 0.0f, pCtrl->m244, 0.0f);
        pCtrl->m244 -= 0.8f;
        sceVu0CopyVector(pos, pCtrl->mPos);
        pos[1] += 20.0f;
        if (!Adj_scr_floor_height_check(&DAT_004c8a60, pos, is_pos, is_norm)) {
            is_norm[0] = 0.0f;
            is_norm[1] = 1.0f;
            is_norm[2] = 0.0f;
            is_norm[3] = 1.0f;
        }
        if (pCtrl->mPos[1] < 20.0f + is_pos[1]) {
            pCtrl->mPos[1] = is_pos[1];
            pCtrl->mFree[0] = 0;
            Set_ground_oil((classOBJ_MODEL *)pCtrl, is_norm, pCtrl->mTimer0 * 12, 1);
            pCtrl->mCondition |= 0x80000000000UL;
            pCtrl->mRno1 = 2;
            pCtrl->mRno2 = 0;
            pCtrl->mRno3 = 0;
            break;
        }
        if (++pCtrl->mFree[1] < 120) {
            get_hit_work_adr(&pCtrl->mHit, 0)->mFlag = 1;
            get_hit_work_adr(&pCtrl->mHit, 0)->m68 = 0;
            get_hit_work_adr(&pCtrl->mHit, 0)->m80 = 0;
            get_hit_work_adr(&pCtrl->mHit, 0)->mA8 = pCtrl->mTimer1;
            get_hit_work_adr(&pCtrl->mHit, 0)->mAttr = 0x30000400000UL;
            get_hit_work_adr(&pCtrl->mHit, 1)->mFlag = 0;
            get_hit_work_adr(&pCtrl->mHit, 2)->mFlag = 0;
        } else {
            pCtrl->mRno1 = 3;
            pCtrl->mRno2 = 0;
            pCtrl->mRno3 = 0;
        }
        break;
    }
}

#endif
