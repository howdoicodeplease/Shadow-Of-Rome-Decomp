// Recovered from c_efc15.cpp: Set_flower_shower_tbl at 0x2e6fa0, 360 bytes.
// Set_flower_shower_tbl

#ifndef RECOVERED_SET_FLOWER_SHOWER_TBL_CPP
#define RECOVERED_SET_FLOWER_SHOWER_TBL_CPP

// Recovered from efc15.cpp: Set_flower_shower_tbl at 0x2e6fa0, 360 bytes.
// Starts the flower showers of a table (ended by an id of 0xffff) whose
// entries belong to the current stage and whose start time has come; the
// first entry that does not qualify stops the scan. Each shower takes its
// area, fall speed, count and position from the entry. Returns the number
// of entries handled.

#include "include/vu0.h"

class classEFC_SYS_COMMON;
class classEFFECT;

struct FLOWER_SET_TBL {
    unsigned short id;             // +0x00
    unsigned short time;           // +0x02
    unsigned char _pad_4[0xc];
    sceVu0FVECTOR pos;             // +0x10
    unsigned short w;              // +0x20
    unsigned short h;              // +0x22
    float spd;                     // +0x24
    unsigned int num;              // +0x28
    unsigned int param;            // +0x2c
    float size;                    // +0x30
    unsigned char _pad_34[0xc];
};

class classEFC15 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char mAlpha_type;     // +0x12
    unsigned char mClut_no;        // +0x13
    unsigned char _pad_14[0xc];
    unsigned int mRgba;            // +0x20
    int mTimer;                    // +0x24
    short mSize;                   // +0x28
    unsigned char _pad_2a[2];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x48 - 0x2d];
    unsigned short mW;             // +0x48
    unsigned short mH;             // +0x4a
    short m4c;                     // +0x4c
    unsigned char _pad_4e[2];
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos_old;        // +0x60
    unsigned char _pad_70[0x90 - 0x70];
    float mSpd;                    // +0x90
    unsigned int mNum;             // +0x94
    int m98;                       // +0x98
};

extern classEFC_SYS_COMMON DAT_004e7490;
extern unsigned char DAT_0053e30f;
extern unsigned short DAT_0053e326;

extern "C" classEFFECT * call(classEFC_SYS_COMMON *, unsigned long);

unsigned int Set_flower_shower_tbl(FLOWER_SET_TBL * pTbl)
{
    unsigned int cnt;
    classEFC15 * pEfc;

    for (cnt = 0; pTbl->id != 0xffff; pTbl++, cnt++) {
        unsigned int stage = DAT_0053e30f;
        if (pTbl->id != stage) {
            break;
        }
        int time = DAT_0053e326;
        if (pTbl->time > time) {
            break;
        }
        {
            unsigned short w;
            unsigned short h;
            float spd;
            unsigned int num;
            float size;
            unsigned long param;
            param = pTbl->param;
            num = pTbl->num;
            h = pTbl->h;
            size = pTbl->size;
            w = pTbl->w;
            spd = pTbl->spd;
            pEfc = (classEFC15 *)call(&DAT_004e7490, ((param & 0xffffffff) << 32) | 0x150008);
            if (pEfc) {
                pEfc->mW = w;
                pEfc->mH = h;
                pEfc->m4c = 0;
                pEfc->mSpd = spd;
                pEfc->mNum = num;
                pEfc->mSize = size;
                pEfc->m98 = 32;
                Vu0CopyVector(pEfc->mPos, pTbl->pos);
                Vu0CopyVectorMove(pEfc->mPos_old, pTbl->pos);
                pEfc->mStatus |= 1;
                pEfc->mRgba = 0x607f7f7f;
                pEfc->mClut_no = 0;
                pEfc->mTimer = 0;
                pEfc->mRno0 = 0;
                pEfc->mAlpha_type = 0;
            }
        }
    }
    return cnt;
}

#endif
