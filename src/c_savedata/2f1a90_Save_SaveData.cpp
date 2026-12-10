// Recovered from c_savedata.cpp: Save_SaveData at 0x2f1a90, 788 bytes.
// id read via a second symbol at 0x4be338 (no CSE), pl_group(unsigned char), RHS in int temp

// classSAVEDATA::Save_SaveData at 0x2f1a90, 788 bytes.

#ifndef RECOVERED_SAVE_SAVEDATA_CPP
#define RECOVERED_SAVE_SAVEDATA_CPP

#include "include/vu0.h"

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;
};

struct PL_SAVE_ITEM {
    short item[52];
};

struct PL_SAVE_INFO {
    unsigned short id;              // +0x00
    unsigned short kind;            // +0x02
    unsigned short m4;              // +0x04
    unsigned char _pad_6[2];
    unsigned long m8;               // +0x08
    short m10;
    short m12;
    short m14;
    short m16;
    signed char m18;
    signed char m19;
    signed char m1a;
    signed char m1b;
    PL_SAVE_ITEM m1c;               // +0x1c
};

class classSAVEDATA {
public:
    unsigned char _pad_0[0xa68];
    unsigned char mPl_id;           // +0xa68
    unsigned char mPl_kind;         // +0xa69
    unsigned char mPl_a6a;          // +0xa6a
    unsigned char _pad_a6b;
    unsigned short mArea;           // +0xa6c
    unsigned short mA6e;            // +0xa6e
    unsigned char _pad_a70[0xa88 - 0xa70];
    short mPos_x;                   // +0xa88
    short mPos_y;
    short mPos_z;
    short mDir_y;                   // +0xa8e
    PL_SAVE_INFO mPl_info[3];       // +0xa90
    unsigned char _pad_c28[0xcb8 - 0xc28];
    unsigned char mCb8[4];          // +0xcb8
    unsigned char mCbc[4];          // +0xcbc
    void Save_SaveData();
};

extern classPLAYER *DAT_004e6e60;
extern PL_SAVE_INFO DAT_004be338;
extern unsigned short DAT_004be338_id;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be560[];
extern unsigned char DAT_004be558[][2];

static inline unsigned char pl_group(unsigned char g)
{
    int ret;
    bool b = true;
    if (g != 0 && g != 3)
        b = false;
    ret = 1;
    if (b)
        ret = 0;
    else
        ret = (g == 1) ? ret : 2;
    return ret;
}

static inline unsigned char pl_group2(int g)
{
    return (g == 0 || g == 3) ? 0 : ((g == 1) ? 1 : 2);
}

void classSAVEDATA::Save_SaveData()
{
    classPLAYER *pPl;
    PL_SAVE_INFO *pInfo;
    int i;

    pPl = DAT_004e6e60;
    if (pPl) {
        mPos_x = pPl->mPos[0];
        mPos_y = pPl->mPos[1];
        mPos_z = pPl->mPos[2];
        mDir_y = pPl->mDir_y;
    }
    mPl_id = DAT_004be338.id;
    mPl_kind = DAT_004be338.kind;
    mPl_a6a = DAT_004be338.m4;
    mArea = DAT_004be2e8;
    mA6e = DAT_004be2f4;
    i = pl_group((DAT_004be338_id >> 4) & 0xf);
    pInfo = &mPl_info[i];
    pInfo->id = DAT_004be338.id;
    pInfo->kind = DAT_004be338.kind;
    pInfo->m4 = DAT_004be338.m4;
    pInfo->m8 = DAT_004be338.m8;
    pInfo->m10 = DAT_004be338.m10;
    pInfo->m12 = DAT_004be338.m12;
    pInfo->m14 = DAT_004be338.m14;
    pInfo->m16 = DAT_004be338.m16;
    pInfo->m18 = DAT_004be338.m18;
    pInfo->m19 = DAT_004be338.m19;
    pInfo->m1a = DAT_004be338.m1a;
    pInfo->m1b = DAT_004be338.m1b;
    pInfo->m1c = DAT_004be338.m1c;
    {
        int v;
        v = DAT_004be560[pl_group((DAT_004be338_id >> 4) & 0xf)];
        mCb8[pl_group2((DAT_004be338_id >> 4) & 0xf)] = v;
        v = DAT_004be558[pl_group((DAT_004be338_id >> 4) & 0xf)][0];
        mCbc[pl_group2((DAT_004be338_id >> 4) & 0xf)] = v;
    }
}

#endif
