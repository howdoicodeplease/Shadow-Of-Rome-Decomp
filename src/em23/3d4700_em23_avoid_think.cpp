// Recovered from em23.cpp: em23_avoid_think at 0x3d4700, 596 bytes.
// em23 avoid think: pick avoid step direction by type and randomness

#ifndef RECOVERED_EM23_AVOID_THINK_CPP
#define RECOVERED_EM23_AVOID_THINK_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classADJ_SCR_MAN;
class classSE_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpMtx)[4][4];
    unsigned char _pad_e4[0x382 - 0xe4];
    short mHp;
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];
    unsigned char _pad_e4[0x380 - 0xe4];
    short mHp_max;
    short mHp;
    unsigned char _pad_384[0x4c8 - 0x384];
    signed char mJump_flag;
    unsigned char m4c9;
    unsigned char _pad_4ca[0x738 - 0x4ca];
    unsigned int mThink;
};

struct EM23_OBJ {
    unsigned char _p[3];
    unsigned char mUse;
};

struct EM23_SHARE {
    unsigned int mThink_old;
    unsigned char _pad_4[2];
    short mTimer;
    unsigned char mWait;
    unsigned char mAction;
    unsigned char _pad_a[6];
    float mDist;
    short mDir;
    short mDir2;
    unsigned int mCount;
    unsigned char _pad_1c;
    unsigned char mTired;
    short mTired_timer;
    unsigned char _pad_20[2];
    short mBerserk_timer;
    unsigned char mBerserk;
    unsigned char mBerserk_cnt;
    unsigned char _pad_26;
    unsigned char mGuard_rate;
    EM23_OBJ *mpObj;
};

extern EM23_SHARE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classSE_MAN DAT_00547280;
extern unsigned char DAT_00485630[];
extern unsigned char DAT_00485650[];
extern unsigned char DAT_00485670[];
extern unsigned char DAT_00485690[];
extern unsigned char DAT_004856b0[];
extern unsigned char DAT_004856d0[];

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void pos_location_info_calc(classEMNPC_CORE *, float *, float *, short *, short *);
extern "C" void em23_camera_control(classEMNPC_CORE *);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);
extern "C" int em_sight_check(classEMNPC_CORE *, float *, int, float *, float, int, int, int, unsigned char);
extern "C" void remove(classSE_MAN *, EM23_OBJ *);
extern "C" int em23_avoid_check(classEMNPC_CORE *);

extern unsigned int DAT_004ec270;
#define RAND_P (&DAT_004ec270)
#define RAND_STEP() (*RAND_P = ((*RAND_P << 1) + (*RAND_P >> 31) + 1) ^ 0x873ca9e5u)

void em23_avoid_think(classEMNPC_CORE *pEm, unsigned char type)
{
    classPLAYER *pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);

    switch (type) {
    case 2:
        DAT_004b1fe4->mAction = 51;
        pEm->mThink = 0x10302;
        pEm->m4c9 = 0;
        break;
    case 3:
        DAT_004b1fe4->mAction = 51;
        pEm->mThink = (((RAND_STEP() & 1) ? 2 : 3) << 16) + 0x302;
        pEm->m4c9 = 0;
        break;
    case 4:
        if (RAND_STEP() & 1) {
            DAT_004b1fe4->mAction = 51;
            pEm->mThink = (((RAND_STEP() & 1) ? 2 : 3) << 16) + 0x302;
            pEm->m4c9 = 0;
        } else {
            DAT_004b1fe4->mAction = 42;
            pEm->mThink = 0xa01;
            pEm->m4c9 = 0;
        }
        break;
    default:
        if (pPl->mCondition & 0x400000000UL) {
            DAT_004b1fe4->mAction = 51;
            if (RAND_STEP() & 1) {
                pEm->mThink = 0x10302;
            } else {
                pEm->mThink = (((RAND_STEP() & 1) ? 2 : 3) << 16) + 0x302;
            }
            pEm->m4c9 = 0;
        } else {
            DAT_004b1fe4->mAction = 48;
            pEm->mThink = 2;
            pEm->m4c9 = 49;
        }
        break;
    }
}

#endif
