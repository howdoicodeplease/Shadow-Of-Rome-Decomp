// Recovered from emc_env_func.cpp: Emc_env_character_target_in_sight_check at 0x28f730, 412 bytes.
// Emc_env_character_target_in_sight_check; obstruct_check inline needed

#ifndef RECOVERED_EMC_ENV_CHARACTER_TARGET_IN_SIGHT_CHECK_CPP
#define RECOVERED_EMC_ENV_CHARACTER_TARGET_IN_SIGHT_CHECK_CPP

// Emc_env_character_target_in_sight_check  0x28f730  (412 bytes)
// Lock-on enemy: checks whether the locked target is still in sight; drops
// the lock when the target model is gone, hidden or not lockable.

#include "include/vu0.h"

struct RES_PARTS {
    unsigned char _pad_0[0xa];
    unsigned char mJnt;             // +0xa
};

struct JOINT_MTX {
    float m[3][4];
    float mPos[4];                  // +0x30
};

extern RES_PARTS **DAT_00432c40[];

class classOBJ_MODEL {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x30 - 1];
    unsigned long mAttr;            // +0x30
};

class classEMNPC_CORE : public classOBJ_MODEL {
public:
    unsigned char _pad_38[0xe0 - 0x38];
    JOINT_MTX *mpBase;              // +0xe0
    int neck_dir_calc(int neck_no);
};

// layout note: mRes_group/mRes_id at +8/+9 live in the base padding
#define RES_GROUP(p) (((unsigned char *)(p))[8])
#define RES_ID(p) (((unsigned char *)(p))[9])

struct SIGHT_INFO {
    unsigned char _pad_0[0x71];
    signed char mParts_id;          // +0x71
};

class classLOCKON_MAN {
public:
    int target_check_sight(classOBJ_MODEL *, float *, classOBJ_MODEL *, float, short, short, int, int, int);
};

extern classLOCKON_MAN DAT_004e7080;

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63c];
    signed char mCtrl_env_type;     // +0x63c
    unsigned char _pad_63d[3];
    classEMNPC_CORE *mpCtrl_env_class; // +0x640
    unsigned char _pad_644[4];
    SIGHT_INFO *m648;               // +0x648
    float mSight_dist;              // +0x64c
    unsigned char _pad_650[4];
    short mSight_ang_x;             // +0x654
    short mSight_ang_y;             // +0x656
    unsigned char _pad_658[0x680 - 0x658];
    short mTarget_lost_time;        // +0x680
    short mTarget_lost_check_timer; // +0x682
    unsigned char _pad_684[0x69c - 0x684];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0x708 - 0x6a0];
    unsigned short mTarget_lock_flag; // +0x708
    unsigned short mTarget_lost_flag; // +0x70a
    unsigned char _pad_70c[0xbaf - 0x70c];
    unsigned char mObstruct_check_mask_flag; // +0xbaf
    void target_unlock(int);
    // inline getter: the flag is computed into a saved register before
    // the neck_dir_calc call (without it the call goes first)
    int obstruct_check() { return (unsigned char)!(mObstruct_check_mask_flag & 1); }
};

int Emc_env_character_target_in_sight_check(classEM_CONTROLLER *pCtrl)
{
    int sight;
    classEMNPC_CORE *pEm;
    classOBJ_MODEL *pObj;
    int jnt_no;
    int parts_id;

    sight = 0;
    switch (pCtrl->mCtrl_env_type) {
    case 0:
        break;
    case 1:
        pObj = pCtrl->mpCharacter_target;
        pEm = pCtrl->mpCtrl_env_class;
        if (pObj == 0)
            break;
        if (pObj->mFlag == 0 || ((unsigned char)(int)pObj->mFlag & 8) || (pObj->mAttr & 0x400000000UL)) {
            sight = 0;
            if (pCtrl->mTarget_lock_flag & 1)
                pCtrl->mTarget_lost_flag |= 1;
            pCtrl->target_unlock(1);
            break;
        }
        jnt_no = DAT_00432c40[RES_GROUP(pEm)][RES_ID(pEm)]->mJnt;
        parts_id = 0;
        if (pCtrl->m648)
            parts_id = pCtrl->m648->mParts_id;
        if (DAT_004e7080.target_check_sight(pEm, pEm->mpBase[jnt_no].mPos, pObj,
                pCtrl->mSight_dist, pCtrl->mSight_ang_y, pCtrl->mSight_ang_x,
                pCtrl->obstruct_check(), parts_id, pEm->neck_dir_calc(-1))) {
            pCtrl->mTarget_lost_check_timer = pCtrl->mTarget_lost_time;
            sight = 1;
        }
        break;
    }
    return sight;
}

#endif
