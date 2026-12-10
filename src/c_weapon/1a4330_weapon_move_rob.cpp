// Recovered from c_weapon.cpp: weapon_move_rob at 0x1a4330, 408 bytes.
// weapon rob tug-of-war between attacker and defender

#ifndef RECOVERED_WEAPON_MOVE_ROB_CPP
#define RECOVERED_WEAPON_MOVE_ROB_CPP

// Recovered from c_weapon.cpp: classWEAPON::weapon_move_rob at 0x1a4330,
// 408 bytes. Handles a weapon being wrestled between two characters.
// Routine 0 clears the hit work and advances. Afterwards, if both the
// robbing attacker and the robbed defender are still in a rob state the
// weapon is thrown; if only the attacker is, it is re-attached; if only the
// defender is, it is released from its old parent and handed to the
// attacker; otherwise it follows its third joint.

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char flag; // +0x0
};

class classHIT {
public:
    unsigned int mWork_num; // +0x0
    HIT_WORK * get_hit_work_adr(int id);
};

class classMODEL_BASE {
public:
    void jnt_parent_reset_all(void);
};

class classMODEL : public classMODEL_BASE {
};

class classOBJ_MODEL;

class classCHARACTER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2; // +0x30
};

class classWEAPON {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;                      // +0x015
    unsigned char _pad_16[0x20 - 0x16];
    unsigned long mCondition;                 // +0x020
    unsigned char _pad_28[0x50 - 0x28];
    classMODEL mModel;                        // +0x050
    unsigned char _pad_51[0x90 - 0x51];
    sceVu0FVECTOR mPos;                       // +0x090
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpMtx)[4][4];                     // +0x0e0
    unsigned char _pad_e4[0x384 - 0xe4];
    classOBJ_MODEL * mpParent;                // +0x384
    classOBJ_MODEL * mpParent_throw;          // +0x388
    classOBJ_MODEL * mpParent_rob_attack;     // +0x38c
    classOBJ_MODEL * mpParent_rob_damage;     // +0x390
    unsigned char _pad_394[2];
    signed char mParent_wep_no_old;           // +0x396
    signed char mParent_jnt_status;           // +0x397
    unsigned char _pad_398[0x4b0 - 0x398];
    classHIT mHit;                            // +0x4b0
    unsigned char _pad_4b4[0x4f9 - 0x4b4];
    unsigned char mWep_blur_status;           // +0x4f9

    int throw_param_set(int flag, classOBJ_MODEL * pObj);
    void release_set(classOBJ_MODEL * pObj, unsigned char flag);
    void weapon_move_rob(void);
};

void classWEAPON::weapon_move_rob(void)
{
    classCHARACTER * pChr;
    unsigned int count;
    unsigned long cond0;
    unsigned long cond1;

    if (mRno1 == 0) {
        for (count = 0; count < mHit.mWork_num; count++) {
            mHit.get_hit_work_adr(count)->flag = 0;
        }
        mWep_blur_status = 0;
        mRno1++;
    } else {
        if (mpParent_rob_attack) {
            cond0 = ((classCHARACTER *)mpParent_rob_attack)->mCondition2 & 0x4fe;
        } else {
            cond0 = -1;
        }
        if (mpParent_rob_damage) {
            cond1 = ((classCHARACTER *)mpParent_rob_damage)->mCondition2 & 0x47e;
        } else {
            cond1 = -1;
        }
        if (cond0 && cond1) {
            throw_param_set(-1, 0);
        } else if (cond0) {
            if (mParent_jnt_status != 2) {
                mParent_jnt_status = 2;
                mRno1 = 0;
            }
        } else if (cond1) {
            pChr = (classCHARACTER *)mpParent;
            if (pChr) {
                mModel.jnt_parent_reset_all();
                release_set((classOBJ_MODEL *)pChr, 0);
            }
            mpParent = mpParent_rob_attack;
            mParent_wep_no_old = -1;
            if (mParent_jnt_status != 2) {
                mParent_jnt_status = 2;
                mRno1 = 0;
            }
        } else {
            sceVu0CopyVector(mPos, mpMtx[3][3]);
        }
    }
    mCondition |= 0x20000000000000;
}

#endif
