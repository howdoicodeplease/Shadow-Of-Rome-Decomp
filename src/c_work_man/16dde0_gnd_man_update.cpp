// Recovered from c_work_man.cpp: gnd_man_update at 0x16dde0, 468 bytes.
// gnd_man_update: two inline helpers

// Recovered from c_work_man.cpp: classWORK_MAN::gnd_man_update at 0x16dde0,
// 468 bytes.
// Spreads floor-height checks for the characters in a work group across
// frames. A character with its own check interval (flag 2) runs when its
// countdown wraps; others run on the frame whose number modulo the group
// size equals their work number. A check starts 20 units above the
// character (plus its height offset) and stores the result.

#ifndef RECOVERED_GND_MAN_UPDATE_CPP
#define RECOVERED_GND_MAN_UPDATE_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;

extern unsigned int DAT_004ecd34;

int Adj_scr_floor_height_check(classADJ_SCR_MAN *pMan, float *pos, float (*is_pos)[4], float (*is_normal)[4]);

class classCHARACTER {
public:
    unsigned char mFlag0;           // +0x0
    unsigned char _pad_1[5];
    unsigned short mFlag6;          // +0x6
    unsigned char _pad_8[4];
    unsigned short mWork_no;        // +0xc
    unsigned char _pad_e[0x31a];
    int mGnd_result;                // +0x328
    unsigned char _pad_32c[4];
    sceVu0FVECTOR mGnd_pos;         // +0x330
    sceVu0FVECTOR mGnd_pos_old;     // +0x340
    sceVu0FVECTOR mGnd_normal;      // +0x350
    classADJ_SCR_MAN *mpGnd_man;    // +0x360
    float *mpGnd_base;              // +0x364
    float *mpGnd_ofs;               // +0x368
    unsigned int mGnd_flag;         // +0x36c
    short mGnd_interval;            // +0x370
    short mGnd_timer;               // +0x372
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *mpNext;          // +0x0
    classCHARACTER *mpCh;           // +0x4
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList[1];       // +0x0
    void gnd_man_update(int group);
};

static inline int gnd_timer_check(classCHARACTER *pCh)
{
    if (--pCh->mGnd_timer < 0) {
        pCh->mGnd_timer = pCh->mGnd_interval;
        return 0;
    }
    return pCh->mGnd_timer;
}

static inline void gnd_check(classCHARACTER *pCh)
{
    sceVu0FVECTOR pos;

    Vu0CopyVector(pos, pCh->mpGnd_base);
    if (pCh->mpGnd_ofs != 0) {
        pos[1] += *pCh->mpGnd_ofs;
    }
    pos[1] += 20.0f;
    pCh->mGnd_flag |= 1;
    Vu0CopyVectorMove(pCh->mGnd_pos_old, pCh->mGnd_pos);
    pCh->mGnd_result = Adj_scr_floor_height_check(pCh->mpGnd_man, pos, (float (*)[4])pCh->mGnd_pos, (float (*)[4])pCh->mGnd_normal);
}

void classWORK_MAN::gnd_man_update(int group)
{
    WORK_MAN_LIST *pList;
    classCHARACTER *pCh;
    int work_num;

    work_num = 0;
    pList = mpList[group];
    while (pList != 0) {
        pList = pList->mpNext;
        work_num++;
    }
    for (pList = mpList[group]; pList != 0; pList = pList->mpNext) {
        pCh = pList->mpCh;
        if (pCh->mFlag0 & 8) {
            continue;
        }
        if (!(pCh->mFlag6 & 0x200)) {
            continue;
        }
        pCh->mGnd_flag &= ~1;
        if (pCh->mGnd_flag & 2) {
            if (gnd_timer_check(pCh) == 0) {
                pCh->mGnd_flag |= 1;
            }
        } else if (DAT_004ecd34 % work_num == pCh->mWork_no) {
            pCh->mGnd_flag |= 1;
        }
        if (pCh->mGnd_flag & 1) {
            gnd_check(pCh);
        }
    }
}

#endif
