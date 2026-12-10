// Recovered from c_weapon_man.cpp: store_world at 0x3083d0, 452 bytes.

#ifndef RECOVERED_STORE_WORLD_CPP
#define RECOVERED_STORE_WORLD_CPP

// Recovered classWEAPON_MAN::store_world at 0x3083d0, 452 bytes.
// When storing is disabled, clears the 256 world-store flags of the current
// stage. Otherwise, for every live weapon that is not attached to a parent
// (attach states 2, 9, 11 and 13), allocates a world unit and saves the
// weapon's life, area, position (snapped to the floor) and direction.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classWORLD_UNIT_MAN;

class classWORLD_UNIT {
public:
    unsigned char _pad_0[0x40];
    short mLife_max;                // +0x40
    short mLife;                    // +0x42
    int mArea_no;                   // +0x44
    unsigned char _pad_48[8];
    sceVu0FVECTOR mPos;             // +0x50
    short mDir;                     // +0x60
};

class classWEAPON {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char mType;            // +0x3
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[0x8b];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2cc];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x13];
    signed char mParent_jnt_status; // +0x397
};

class WORK_MAN_LIST {
public:
    WORK_MAN_LIST *next;            // +0x0
    classWEAPON *pWork;             // +0x4
};

class classWEAPON_MAN {
public:
    int mStore_enable_flag; // +0x0
    void store_world(void);
};

extern unsigned short DAT_004be2e8 __attribute__((section(".data")));
extern unsigned int DAT_005522a4[];
extern WORK_MAN_LIST *DAT_004e69f0;
extern int DAT_00526aa0 __attribute__((section(".data")));
extern int DAT_004c8ad0 __attribute__((section(".data")));
extern "C" classWORLD_UNIT *malloc(classWORLD_UNIT_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, int);

void classWEAPON_MAN::store_world(void)
{
    WORK_MAN_LIST *pList;
    classWEAPON *pWep;
    classWORLD_UNIT *pUnit;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR vec2;
    int i;
    int flag_no;

    if (mStore_enable_flag == 0) {
        flag_no = (DAT_004be2e8 & 0xf) << 8;
        for (i = 0; i < 256; i++) {
            DAT_005522a4[(unsigned int)flag_no >> 5] &= ~(1 << (flag_no & 0x1f));
            flag_no++;
        }
        return;
    }
    for (pList = DAT_004e69f0; pList != 0; pList = pList->next) {
        pWep = pList->pWork;
        if (pWep->mBe_flag & 8) continue;
        switch (pWep->mParent_jnt_status) {
        case 2:
        case 9:
        case 11:
        case 13:
            continue;
        }
        pUnit = malloc((classWORLD_UNIT_MAN *)&DAT_00526aa0, 68, pWep->mId, pWep->mType, pWep->mKind);
        if (pUnit == 0) continue;
        pUnit->mLife_max = pWep->mLife_max;
        pUnit->mLife = pWep->mLife;
        pUnit->mArea_no = DAT_004be2e8;
        Vu0CopyVector(pUnit->mPos, pWep->mPos);
        Vu0CopyVectorMove(vec2, pWep->mPos);
        vec2[1] += 5.0f;
        if (Adj_scr_floor_height_check((classADJ_SCR_MAN *)&DAT_004c8ad0, vec2, vec, 0)) {
            pUnit->mPos[1] = vec[1];
        }
        pUnit->mDir = pWep->mDir_y;
    }
}

#endif
