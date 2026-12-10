// Recovered from wep_opt.cpp: Wpa8_prog at 0x26da80, 728 bytes.
// Wpa8 prog

// Recovered from wep_opt.cpp: Wpa8_prog at 0x26da80, 728 bytes.
// Weapon a8 program. While its hit mode (+0x551) is 1 or 2 and the weapon is
// held or thrown (mode 10 or 6) it keeps the matching attack bit on hit work
// 0; in mode 1 it also registers itself at 0x560758 when the player is
// within 400 units of it and 600 of its owner. Otherwise it drops the hit
// mode and the bit. Every frame it updates its push-out box (passable only
// in mode 0), plays effect 43 while in mode 9 (and the second mode is not 9), and runs its sub-program for
// its +0x399 state while in mode 9, 10 or 11.

#ifndef RECOVERED_WPA8_PROG_CPP
#define RECOVERED_WPA8_PROG_CPP

#include "include/vu0.h"

class classEFFECT;

struct HIT_WORK {
    unsigned char _pad_0[0xb0];
    unsigned long mAttr2;           // +0xb0
};

class classHIT {
public:
    unsigned char _pad_0[1];
    HIT_WORK *get_hit_work_adr(int id);
};

class classADJ_OBJ {
public:
    unsigned char _pad_0[0xc];
    unsigned int mFlag;             // +0xc
    void prepare(void);
};

class classWORK_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classWEAPON {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char _pad_15[6];
    unsigned char mFlag1b;          // +0x1b
    unsigned char _pad_1c[0x74];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x1e0];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_290[0xf8];
    classWORK_CORE *mpOwner;        // +0x388
    unsigned char _pad_38c[0xb];
    signed char mMode;              // +0x397
    signed char mMode2;             // +0x398
    signed char mState;             // +0x399
    unsigned char _pad_39a[0x116];
    classHIT mHit;                  // +0x4b0
    unsigned char _pad_4b1[0xa0];
    signed char mHit_mode;          // +0x551
};

void Obj_adjust(classADJ_OBJ *pAdj_main, unsigned int opt_flag);
classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);
void wpa8_prog_00(classWEAPON *pWep);
void wpa8_prog_01(classWEAPON *pWep);

extern "C" float sqrtf(float);

#define PLAYER_WORK   (*(classWORK_CORE **)0x4e6e60)
#define WEP_TARGET    (*(classWEAPON **)0x560758)

void Wpa8_prog(classWEAPON *pWep)
{
    if (pWep->mRno0 == 2) {
        return;
    }
    switch (pWep->mHit_mode) {
    case 1:
        switch (pWep->mMode) {
        case 6:
        case 10:
            pWep->mHit.get_hit_work_adr(0)->mAttr2 |= (unsigned long)0x20000 << 32;
            if (sqrtf((PLAYER_WORK->mPos[0] - pWep->mPos[0]) * (PLAYER_WORK->mPos[0] - pWep->mPos[0])
                    + (PLAYER_WORK->mPos[2] - pWep->mPos[2]) * (PLAYER_WORK->mPos[2] - pWep->mPos[2])) < 400.0f &&
                sqrtf((PLAYER_WORK->mPos[0] - pWep->mpOwner->mPos[0]) * (PLAYER_WORK->mPos[0] - pWep->mpOwner->mPos[0])
                    + (PLAYER_WORK->mPos[2] - pWep->mpOwner->mPos[2]) * (PLAYER_WORK->mPos[2] - pWep->mpOwner->mPos[2])) < 600.0f &&
                WEP_TARGET == 0) {
                WEP_TARGET = pWep;
            }
            break;
        default:
            pWep->mHit_mode = 0;
            pWep->mHit.get_hit_work_adr(0)->mAttr2 &= ~((unsigned long)0x20000 << 32);
            break;
        }
        break;
    case 2:
        switch (pWep->mMode) {
        case 6:
        case 10:
            pWep->mHit.get_hit_work_adr(0)->mAttr2 |= (unsigned long)0x40000 << 32;
            break;
        default:
            pWep->mHit_mode = 0;
            pWep->mHit.get_hit_work_adr(0)->mAttr2 &= ~((unsigned long)0x40000 << 32);
            break;
        }
        break;
    }
    pWep->mAdj.prepare();
    if (pWep->mMode == 0) {
        pWep->mAdj.mFlag &= ~1;
    } else {
        pWep->mAdj.mFlag |= 1;
    }
    Obj_adjust(&pWep->mAdj, 0);
    if (pWep->mMode == 9 && pWep->mMode2 != 9) {
        Set_all_tbl_efc_pos(43, 1024, pWep->mPos);
    }
    if (pWep->mMode != 10 && pWep->mMode != 11 && pWep->mMode != 9) {
        return;
    }
    switch (pWep->mState) {
    case 10:
        if (pWep->mFlag1b) {
            wpa8_prog_00(pWep);
        }
        break;
    case 11:
        wpa8_prog_01(pWep);
        break;
    }
}

#endif
