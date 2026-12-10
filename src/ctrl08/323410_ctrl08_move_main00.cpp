// Recovered from ctrl08.cpp: ctrl08_move_main00 at 0x323410, 440 bytes.
// ctrl08_move_main00

#ifndef RECOVERED_CTRL08_MOVE_MAIN00_CPP
#define RECOVERED_CTRL08_MOVE_MAIN00_CPP

// Recovered from ctrl08.cpp: ctrl08_move_main00 at 0x323410, 440 bytes.
// A looping sound controller. When the controller's point is more than
// 1000 units from the listener it stops the sound (one of two, by the
// data's type) and resets the countdown to one frame. Otherwise it counts
// down, and on reaching zero plays the sound again at its point and
// restarts the countdown from the interval; between plays it keeps the
// sound updated. It ends once the data's flag bit is cleared. The player's
// work is fetched but not used.

#include "include/vu0.h"

class classWORK_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
};

struct CTRL_DATA {
    unsigned char _pad_0;
    unsigned char mType;           // +0x01
    unsigned char _pad_2[0x20 - 2];
    unsigned long mFlag;           // +0x20
};

class classCTRL {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x380 - 0xa0];
    CTRL_DATA * mpData;            // +0x380
    unsigned char _pad_384[0x3b0 - 0x384];
    int mFree[32];                 // +0x3b0
};

extern int DAT_004e69e0;
extern float * DAT_00507e20;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" float Fpu_distance(float *, float *);
extern "C" void Se_kill(unsigned int, void *);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);

#define SND_POS DAT_00507e20

void ctrl08_move_main00(classCTRL * pCtrl)
{
    float dist;
    classPLAYER * pPl;
    sceVu0FVECTOR pos;

    pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    sceVu0CopyVector(pos, pCtrl->mPos);
    pos[3] = 1.0f;
    dist = Fpu_distance(SND_POS, pos);
    if (dist > 1000.0f) {
        if (pCtrl->mpData->mType < 4) {
            Se_kill(0x4c00600, pCtrl);
        } else {
            Se_kill(0x3c00600, pCtrl);
        }
        pCtrl->mFree[1] = 1;
    } else if (!--pCtrl->mFree[1]) {
        pCtrl->mFree[1] = pCtrl->mFree[0];
        if (pCtrl->mpData->mType < 4) {
            se_call(0x4c00600, pCtrl, pos, 0, 0, 0);
        } else {
            se_call(0x3c00600, pCtrl, pos, 0, 0, 0);
        }
    } else {
        if (pCtrl->mpData->mType < 4) {
            se_call(0x4c00600, pCtrl, pos, 4, 0, 0);
        } else {
            se_call(0x3c00600, pCtrl, pos, 4, 0, 0);
        }
    }
    if (!(pCtrl->mpData->mFlag & 0x20000000000UL)) {
        pCtrl->mRno1 = 3;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
    }
}

#endif
