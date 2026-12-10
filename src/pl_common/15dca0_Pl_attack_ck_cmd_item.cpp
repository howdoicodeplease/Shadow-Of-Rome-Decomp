// Recovered from pl_common.cpp: Pl_attack_ck_cmd_item at 0x15dca0, 696 bytes.
// Pl_attack_ck_cmd_item

#ifndef RECOVERED_PL_ATTACK_CK_CMD_ITEM_CPP
#define RECOVERED_PL_ATTACK_CK_CMD_ITEM_CPP

// Recovered from pl_common.cpp: Pl_attack_ck_cmd_item at 0x15dca0, 696
// bytes. Checks the item attack buttons. The right-hand button attacks
// with the right-hand item, or uses an aimed item (moving to the aiming
// state outside first-person view when standing); returns 1. The left-hand
// button attacks with the left-hand item, or for a grabbing item grabs the
// locked-on enemy when it is close, level, facing the same way, in sight
// and free to be grabbed (otherwise it just swings); returns 2. The attack
// variant depends on the mode.

#include "include/vu0.h"

class classWORK_CORE;

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;               // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;               // +0x014
    unsigned char _pad_15[0x20 - 0x15];
    unsigned long mCondition;          // +0x020
    unsigned char _pad_28[8];
    unsigned long mCondition2;         // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;                // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                      // +0x0b2
    unsigned char _pad_b4[0x448 - 0xb4];
    unsigned long m448;                // +0x448
    unsigned char _pad_450[0x48e - 0x450];
    signed char m48e;                  // +0x48e
    unsigned char _pad_48f[0x51c - 0x48f];
    classWEAPON * mpWeapon[2];         // +0x51c
    unsigned char _pad_524[0x5d8 - 0x524];
    unsigned char mCamera_fps_mode;    // +0x5d8
    unsigned char _pad_5d9[0x6e0 - 0x5d9];
    classCHARACTER * mpLockon_manual;  // +0x6e0
    unsigned char _pad_6e4[0x7f4 - 0x6e4];
    unsigned int mPad_trg;             // +0x7f4
};

class classPLAYER : public classCHARACTER {
};

extern "C" float sqrtf(float);
extern "C" void Pl_attack_param_set(classPLAYER *, unsigned int, unsigned int);
extern "C" int Dir_diff_get(int, int);
extern "C" int Obstruct_check(classWORK_CORE *, float *, float *, unsigned int);
extern "C" void com_damage_hold_param_set(classCHARACTER *, classCHARACTER *, int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int Pl_attack_ck_cmd_item(classPLAYER * pPl, int mode)
{
    classCHARACTER * pChar = pPl->mpLockon_manual;
    classWEAPON * pWep_rh = pPl->mpWeapon[0];
    classWEAPON * pWep_lh = pPl->mpWeapon[1];
    unsigned int attr0;
    unsigned int attr1;

    if (!mode) {
        attr0 = 17;
        attr1 = 34;
    } else {
        attr0 = 273;
        attr1 = 290;
    }
    if ((pPl->mPad_trg & 0x20000) && pWep_rh) {
        if (pWep_rh->mAttr & 0x1000000) {
            Pl_attack_param_set(pPl, 0, attr0);
            return 1;
        }
        if (pWep_rh->mAttr & 0x8000) {
            if (!pPl->mCamera_fps_mode) {
                if (!mode) {
                    *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1002b00;
                }
                Pl_attack_param_set(pPl, 7, attr0 | 0x100);
            } else {
                Pl_attack_param_set(pPl, 7, attr0);
            }
            return 1;
        }
    }
    if ((pPl->mPad_trg & 0x40000) && pWep_lh) {
        if (pWep_lh->mAttr & 0x1000000) {
            Pl_attack_param_set(pPl, 1, attr1);
            return 2;
        }
        if (pWep_lh->mAttr & 0x10000000) {
            if (pChar
                && !(pChar->m448 & 0x1000000000UL)
                && !(pPl->mCondition & 0x2000000000UL)
                && sqrtf((pChar->mPos[0] - pPl->mPos[0]) * (pChar->mPos[0] - pPl->mPos[0])
                       + (pChar->mPos[2] - pPl->mPos[2]) * (pChar->mPos[2] - pPl->mPos[2])) < 180.0f
                && ABS(pPl->mPos[1] - pChar->mPos[1]) < 15.0f
                && ABS(Dir_diff_get(pPl->mDir_y, pChar->mDir_y)) < 1024
                && !Obstruct_check((classWORK_CORE *)pPl, pChar->mPos, pPl->mPos, 1)
                && !pChar->m48e
                && !(pChar->mCondition2 & 0x100000000UL)) {
                com_damage_hold_param_set(pPl, pChar, 1, 0);
            } else {
                Pl_attack_param_set(pPl, 1, attr1);
            }
            return 2;
        }
    }
    return 0;
}

#endif
