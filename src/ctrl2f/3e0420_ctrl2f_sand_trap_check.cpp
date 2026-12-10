// Recovered from ctrl2f.cpp: ctrl2f_sand_trap_check at 0x3e0420, 368 bytes.
// ctrl2f sand trap

// Recovered from ctrl2f.cpp: ctrl2f_sand_trap_check at 0x3e0420, 368 bytes.
// Sand trap pull for controller 2f. For each character in the given work
// group, it skips the character if flag bit 3 is set, if the character is
// airborne, if none of the qualifying condition bits are set, or if
// condition bit 49 is set. Otherwise, when the character is within the
// trap's radius but more than 100 units from its centre, it pushes the
// character horizontally toward the centre at the trap's pull speed.

#ifndef RECOVERED_CTRL2F_SAND_TRAP_CHECK_CPP
#define RECOVERED_CTRL2F_SAND_TRAP_CHECK_CPP

#include "include/vu0.h"

class classCHARACTER {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x1f];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x58];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x428];
    signed char mJump_flag;         // +0x4c8

    void aux_trans_set(float *trans);
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;            // +0x0
    classCHARACTER *pChar;          // +0x4
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList[16];      // +0x0
};

class classCTRL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x1c0];
    float mRange;                   // +0x260
    unsigned char _pad_264[4];
    float mPull_spd;                // +0x268
};

extern classWORK_MAN DAT_004e69e0;

extern "C" float sqrtf(float);

void ctrl2f_sand_trap_check(classCTRL *pCtrl, int group)
{
    WORK_MAN_LIST *pList;
    classCHARACTER *pChar;
    float dis;
    sceVu0FVECTOR vec;

    for (pList = DAT_004e69e0.mpList[group]; pList != 0; pList = pList->next) {
        pChar = pList->pChar;
        if (pChar->mFlag & 8) {
            continue;
        }
        if (pChar->mJump_flag) {
            continue;
        }
        if (!(pChar->mCondition & 0x22000041) &&
            !(pChar->mCondition2 & (((unsigned long)20 << 32) | 8))) {
            continue;
        }
        if (pChar->mCondition & ((unsigned long)0x20000 << 32)) {
            continue;
        }
        dis = sqrtf((pChar->mPos[0] - pCtrl->mPos[0]) * (pChar->mPos[0] - pCtrl->mPos[0])
                  + (pChar->mPos[2] - pCtrl->mPos[2]) * (pChar->mPos[2] - pCtrl->mPos[2]));
        if (dis <= pCtrl->mRange && !(dis <= 100.0f)) {
            sceVu0SubVector(vec, pCtrl->mPos, pChar->mPos);
            vec[3] = 0.0f;
            vec[1] = 0.0f;
            sceVu0Normalize(vec, vec);
            sceVu0ScaleVector(vec, vec, pCtrl->mPull_spd);
            pChar->aux_trans_set(vec);
        }
    }
}

#endif
