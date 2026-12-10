// Recovered from ctrl09.cpp: ctrl09_move_main00 at 0x323e20, 728 bytes.

#ifndef RECOVERED_CTRL09_MOVE_MAIN00_CPP
#define RECOVERED_CTRL09_MOVE_MAIN00_CPP

// Recovered from ctrl09.cpp: ctrl09_move_main00 at 0x323e20, 728 bytes.
// Falling blob of oil. For the first frames it grows its hit sphere. Each
// frame it drops a little faster and checks the floor under it: when it
// lands it leaves an oil patch sized by its strength and moves to the landed
// state. While falling (up to 120 frames) its hit sphere is live, with a
// stronger attribute once it has hit something; after that it dies.

#include "include/vu0.h"

class classOBJ_MODEL;
class classADJ_SCR_MAN;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x13];
    float mSize;                    // +0x14
    unsigned char _pad_18[0x48];
    int mPower;                     // +0x60
    unsigned char _pad_64[4];
    short mDir;                     // +0x68
    unsigned char _pad_6a[6];
    unsigned long mAttr;            // +0x70
    unsigned long mHit_attr;        // +0x78
    unsigned char mType;            // +0x80
    unsigned char _pad_81;
    short mDamage;                  // +0x82
};

class classHIT {
public:
    unsigned char _pad_0[1];
    void prepare();
    HIT_WORK *get_hit_work_adr(int no);
};

class classCTRL {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char mFree1;           // +0x19
    unsigned char _pad_1a[6];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x1a4];
    float mSpd_y;                   // +0x244
    unsigned char _pad_248[0x28];
    short mTimer0;                  // +0x270
    short mTimer1;                  // +0x272
    unsigned char _pad_274[0x10c];
    int mPower;                     // +0x380
    classHIT mHit;                  // +0x384
    unsigned char _pad_385[0x2b];
    int mFree[32];                  // +0x3b0
};

extern classADJ_SCR_MAN DAT_004c8a60;
void Pos_set(classOBJ_MODEL *pObj, float x, float y, float z);
int Adj_scr_floor_height_check(classADJ_SCR_MAN *pMan, float *pos, float (*is_pos)[4], float (*is_norm)[4]);
unsigned int Set_ground_oil(classOBJ_MODEL *pObj, float *norm, unsigned short size, unsigned char type);

void ctrl09_move_main00(classCTRL *pCtrl)
{
    HIT_WORK *pHit;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    unsigned long attr;

    pCtrl->mHit.prepare();
    attr = pCtrl->mHit.get_hit_work_adr(0)->mHit_attr;
    switch (pCtrl->mRno2) {
    case 0:
        if (++pCtrl->mFree[0] >= 4) {
            pCtrl->mRno2++;
        }
        pCtrl->mHit.get_hit_work_adr(0)->mSize = (pCtrl->mTimer0 * pCtrl->mFree[0]) / 4;
    case 1:
        if (attr & 0xc4000) {
            pCtrl->mFree1 = 1;
        }
        Pos_set((classOBJ_MODEL *)pCtrl, 0.0f, pCtrl->mSpd_y, 0.0f);
        pCtrl->mSpd_y -= 0.8f;
        sceVu0CopyVector(pos, pCtrl->mPos);
        pos[1] += 50.0f;
        if (!Adj_scr_floor_height_check(&DAT_004c8a60, pos, (float (*)[4])is_pos, (float (*)[4])is_norm)) {
            is_norm[0] = 0.0f;
            is_norm[1] = 1.0f;
            is_norm[2] = 0.0f;
            is_norm[3] = 1.0f;
        }
        if (pCtrl->mPos[1] < is_pos[1] + 20.0f) {
            pCtrl->mPos[1] = is_pos[1];
            pCtrl->mFree[0] = 0;
            Set_ground_oil((classOBJ_MODEL *)pCtrl, is_norm, pCtrl->mTimer0 * 12, pCtrl->mFree0);
            pCtrl->mCondition |= 0x40000000000;
            pCtrl->mRno1 = 2;
            pCtrl->mRno2 = 0;
            pCtrl->mRno3 = 0;
        } else if (++pCtrl->mFree[1] < 120) {
            pCtrl->mHit.get_hit_work_adr(0)->mFlag = 1;
            pCtrl->mHit.get_hit_work_adr(0)->mPower = pCtrl->mPower;
            pCtrl->mHit.get_hit_work_adr(0)->mDir = 0;
            pCtrl->mHit.get_hit_work_adr(0)->mType = 0;
            pCtrl->mHit.get_hit_work_adr(0)->mDamage = pCtrl->mTimer1;
            if (pCtrl->mFree1 == 0) {
                pCtrl->mHit.get_hit_work_adr(0)->mAttr = 0x30000200000;
            } else {
                pCtrl->mHit.get_hit_work_adr(0)->mAttr = 0x30000280000;
            }
            pCtrl->mHit.get_hit_work_adr(1)->mFlag = 0;
            pCtrl->mHit.get_hit_work_adr(2)->mFlag = 0;
        } else {
            pCtrl->mRno1 = 3;
            pCtrl->mRno2 = 0;
            pCtrl->mRno3 = 0;
        }
        break;
    }
}

#endif
