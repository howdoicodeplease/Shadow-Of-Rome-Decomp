// Recovered from emc_env_func.cpp: Emc_env_damage_target_search at 0x28ffc0, 456 bytes.

#ifndef RECOVERED_EMC_ENV_DAMAGE_TARGET_SEARCH_CPP
#define RECOVERED_EMC_ENV_DAMAGE_TARGET_SEARCH_CPP

// Recovered Emc_env_damage_target_search at 0x28ffc0, 456 bytes.
// For a character-type controller environment, consumes the character's
// damage flag and turns the attacker into a target: a weapon attacker sets
// the damage position, a character attacker of an enemy group becomes the
// damage target (unless the player is protected). Without an attacker, the
// kept damage position is used. Returns the damage flag.

#include "include/vu0.h"

class classWORK_CORE;

class classCHARACTER {
public:
    unsigned char mBe_flag;             // +0x0
    unsigned char mGroup;               // +0x1
    unsigned char _pad_2[0x8e];
    sceVu0FVECTOR mPos;                 // +0x90
    unsigned char _pad_a0[0x3b0];
    unsigned char mChar_group;          // +0x450
    unsigned char _pad_451;
    unsigned char mTarget_char_group;   // +0x452
    unsigned char _pad_453[0x25];
    classCHARACTER *mpDamage_parent;    // +0x478
    unsigned char _pad_47c[0x2a0];
    unsigned char mDamage_flag;         // +0x71c
    unsigned char _pad_71d[0x35];
    unsigned char mDamage_target_group; // +0x752
    unsigned char _pad_753[0x5d];
    sceVu0FVECTOR mDamage_pos_keep;     // +0x7b0
};

class classEMNPC_CORE : public classCHARACTER {
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63c];
    signed char mCtrl_env_type;         // +0x63c
    unsigned char _pad_63d[3];
    classWORK_CORE *mpCtrl_env_class;   // +0x640
    unsigned char _pad_644[0x68];
    classCHARACTER *mpDamage_target;    // +0x6ac
    unsigned char _pad_6b0[0x10];
    sceVu0FVECTOR mDamage_pos_target;   // +0x6c0
    unsigned char _pad_6d0[0x34];
    unsigned short mTarget_set_flag;    // +0x704
    unsigned short mTarget_detect_flag; // +0x706
    unsigned short mTarget_lock_flag;   // +0x708
    unsigned char _pad_70a[0x49f];
    signed char mPl_protect_flag;       // +0xba9
};

extern char DAT_004a0490[];
extern "C" void FUN_00126f60(const char *);

int Emc_env_damage_target_search(classEM_CONTROLLER *pCtrl)
{
    int flag = 0;
    classEMNPC_CORE *pEm;
    classCHARACTER *pTg;

    switch (pCtrl->mCtrl_env_type) {
    case 0:
        flag = 0;
        break;
    case 1:
        pEm = (classEMNPC_CORE *)pCtrl->mpCtrl_env_class;
        flag = pEm->mDamage_flag;
        if (flag == 0) break;
        pEm->mDamage_flag = 0;
        pTg = pEm->mpDamage_parent;
        if (pTg != 0) {
            if (pTg->mGroup != pEm->mDamage_target_group) return flag;
            switch (pEm->mDamage_target_group) {
            case 4:
                if (pCtrl->mPl_protect_flag) break;
                pCtrl->mTarget_detect_flag |= 0x10;
                if (pCtrl->mTarget_lock_flag & 0x10) break;
                pCtrl->mTarget_set_flag |= 0x10;
                sceVu0CopyVector(pCtrl->mDamage_pos_target, pTg->mPos);
                break;
            case 2:
            case 1:
                if (pCtrl->mPl_protect_flag) break;
            case 0:
                if (pEm == pTg) break;
                if (!(pEm->mTarget_char_group & (1 << pTg->mChar_group))) break;
                pCtrl->mTarget_detect_flag |= 4;
                if (pCtrl->mTarget_lock_flag & 4) break;
                pCtrl->mTarget_set_flag |= 4;
                pCtrl->mpDamage_target = pTg;
                break;
            }
            if (pCtrl->mpDamage_target != 0 && pCtrl->mpDamage_target->mGroup == 8) {
                FUN_00126f60(DAT_004a0490);
            }
        } else {
            pCtrl->mTarget_detect_flag |= 0x10;
            if (pCtrl->mTarget_lock_flag & 0x10) break;
            pCtrl->mTarget_set_flag |= 0x10;
            sceVu0CopyVector(pCtrl->mDamage_pos_target, pEm->mDamage_pos_keep);
        }
        break;
    }
    return flag;
}

#endif
