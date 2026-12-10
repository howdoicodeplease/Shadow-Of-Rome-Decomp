// Recovered from c_em_controller.cpp: target_pos_get at 0x234a30, 1456 bytes.

// Recovered from c_em_controller.cpp: classEM_CONTROLLER::target_pos_get at 0x234a30, 1456 bytes.
// Looks up the position (and area) of one of the controller's targets, picked
// by a single flag bit: the linked work objects (lock-on, leader, partner and
// so on) or one of two fixed points. Enemy-type objects give their floor
// position and own area; player-side objects give their body position and
// the current stage area. Returns 0 when that target is not set.

#ifndef RECOVERED_TARGET_POS_GET_CPP
#define RECOVERED_TARGET_POS_GET_CPP

#include "include/vu0.h"

class classWORK_CORE {
public:
    unsigned char m0;               // +0x00
    unsigned char mKind;            // +0x01
    unsigned char _pad_2[0x44 - 0x2];
    int mArea;                      // +0x44
    unsigned char _pad_48[8];
    sceVu0FVECTOR mFloor_pos;       // +0x50
    unsigned char _pad_60[0x30];
    sceVu0FVECTOR mPos;             // +0x90
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x69c];
    classWORK_CORE * mpTarget1;     // +0x69c
    classWORK_CORE * mpTarget100;   // +0x6a0
    classWORK_CORE * mpTarget2;     // +0x6a4
    classWORK_CORE * mpTarget40;    // +0x6a8
    classWORK_CORE * mpTarget4;     // +0x6ac
    classWORK_CORE * mpTarget8;     // +0x6b0
    unsigned char _pad_6b4[0xc];
    sceVu0FVECTOR mPoint10;         // +0x6c0
    sceVu0FVECTOR mPoint20;         // +0x6d0
    unsigned char _pad_6e0[4];
    classWORK_CORE * mpTarget200;   // +0x6e4

    int target_pos_get(float * pos, int * pArea, int target);
};

extern unsigned short DAT_004be2e8;

static inline void work_pos_get(classWORK_CORE * pWork, float * pos, int * pArea)
{
    switch (pWork->mKind) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 8:
        sceVu0CopyVector(pos, pWork->mPos);
        if (pArea) {
            *pArea = DAT_004be2e8;
        }
        break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x44:
    case 0x48:
        sceVu0CopyVector(pos, pWork->mFloor_pos);
        if (pArea) {
            *pArea = pWork->mArea;
        }
        break;
    }
}

int classEM_CONTROLLER::target_pos_get(float * pos, int * pArea, int target)
{
    switch (target) {
    case 0x1:
        if (mpTarget1) {
            work_pos_get(mpTarget1, pos, pArea);
            return 1;
        }
        break;
    case 0x2:
        if (mpTarget2) {
            work_pos_get(mpTarget2, pos, pArea);
            return 1;
        }
        break;
    case 0x4:
        if (mpTarget4) {
            work_pos_get(mpTarget4, pos, pArea);
            return 1;
        }
        break;
    case 0x8:
        if (mpTarget8) {
            work_pos_get(mpTarget8, pos, pArea);
            return 1;
        }
        break;
    case 0x10:
        sceVu0CopyVector(pos, mPoint10);
        if (pArea) {
            *pArea = -1;
        }
        return 1;
    case 0x20:
        sceVu0CopyVector(pos, mPoint20);
        if (pArea) {
            *pArea = -1;
        }
        return 1;
    case 0x40:
        if (mpTarget40) {
            work_pos_get(mpTarget40, pos, pArea);
            return 1;
        }
        break;
    case 0x100:
        if (mpTarget100) {
            work_pos_get(mpTarget100, pos, pArea);
            return 1;
        }
        break;
    case 0x200:
        if (mpTarget200) {
            work_pos_get(mpTarget200, pos, pArea);
            return 1;
        }
        break;
    }
    return 0;
}

#endif
