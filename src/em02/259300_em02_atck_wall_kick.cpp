// Recovered from em02.cpp: em02_atck_wall_kick at 0x259300, 1304 bytes.
// em02 wall kick attack

// Recovered from em02.cpp: em02_atck_wall_kick at 0x259300, 1304 bytes.
// em02 runs at a wall, kicks off it and lands behind its target. State 0
// looks for a wall within 200 of a point 180 above the controller's
// environment position; without one it ends the action and returns at
// once. Otherwise it starts the run-up. State 1 jumps at the wall, state 2
// rises until it touches the wall and then either kicks off (state 3) or
// falls back (state 10). State 3 is the kick-off with homing on the target,
// state 4 the fall and landing, and states 5 and 11 wait for the landing
// motion and end the action.

#ifndef RECOVERED_EM02_ATCK_WALL_KICK_CPP
#define RECOVERED_EM02_ATCK_WALL_KICK_CPP

#include "include/vu0.h"

class classCHARACTER;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);

    unsigned char _pad_4[0x34 - 4];
    unsigned int mFlag;             // +0x34
};

struct EMC_ENV {
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x244 - 0x220];
    float mSpd_y;                   // +0x244
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[0x4c4 - 0x24c];
    int mScr_adj_flag;              // +0x4c4
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x67c - 0x4c9];
    signed char mNo_fall_damage_flag; // +0x67c
    unsigned char _pad_67d[0x750 - 0x67d];
    short mNeck_adj_flag;           // +0x750
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x5d4];
    int mEmc_result_reg;            // +0x5d4
    unsigned char _pad_5d8[0x631 - 0x5d8];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char _pad_633[0x640 - 0x633];
    EMC_ENV *mpCtrl_env_class;      // +0x640
    unsigned char _pad_644[0x69c - 0x644];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
};

extern "C" int around_wall_check_main(EMC_ENV *, float *, int, float, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_motion_set(classCHARACTER *);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void Pos_set(classEMNPC_EX *, float, float, float);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void com_attack_param_set(classCHARACTER *);

static inline int wall_ck(classEM_CONTROLLER *pCtrl, EMC_ENV *pEnv)
{
    sceVu0FVECTOR pos;

    sceVu0CopyVector(pos, pEnv->mPos);
    pos[1] += 180.0f;
    if ((pCtrl->mEmc_result_reg = around_wall_check_main(pEnv, pos, 0, 200.0f, 0x80000055)) != 0) {
        return 1;
    }
    return 0;
}

static inline void wall_kick_fall(classEMNPC_EX *pEm)
{
    pEm->mSpd_y -= 1.5f;
    Pos_set(pEm, 0.0f, pEm->mSpd_y, pEm->mSpd_z);
}

void em02_atck_wall_kick(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classOBJ_MODEL *pObj;

    pObj = pCtrl->mpCharacter_target;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (!wall_ck(pCtrl, pCtrl->mpCtrl_env_class)) {
            func_253ba0(pEm, pCtrl);
            Human_motion_set(pEm, 10, 10, 0);
            return;
        }
        pEm->mCondition |= 0x80000000UL;
        com_attack_param_init((classCHARACTER *)pEm, 0, 2);
        com_wep_motion_set((classCHARACTER *)pEm);
        pEm->mpMotion->frame_add_set(2595, 64);
        pEm->mNeck_adj_flag = 1;
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            com_wep_motion_set((classCHARACTER *)pEm);
            pEm->mpMotion->frame_add_set(2596, 64);
            pEm->mSpd_z = 16.666666f;
            pEm->mSpd_y = 24.0f;
            pEm->mJump_flag = 1;
            pEm->mNo_fall_damage_flag = 1;
            pCtrl->mTask_rno1++;
            pCtrl->mTask_rno2 = 0;
        }
        break;
    case 2:
        wall_kick_fall(pEm);
        if (pEm->mScr_adj_flag) {
            pEm->mSpd_z = 0.0f;
            pCtrl->mTask_rno2 = 1;
        }
        if (pEm->mpMotion->v1(0) != 0) {
            com_wep_motion_set((classCHARACTER *)pEm);
            if (pCtrl->mTask_rno2) {
                pEm->mpMotion->frame_add_set(1317, 64);
                pCtrl->mTask_rno1++;
            } else {
                pEm->mpMotion->frame_add_set(1313, 64);
                pEm->mSpd_z = -pEm->mSpd_z / 2.0f;
                pCtrl->mTask_rno1 = 10;
            }
        }
        break;
    case 3:
        if (pEm->mpMotion->v1(0) != 0) {
            com_wep_motion_set((classCHARACTER *)pEm);
            pEm->mpMotion->frame_add_set(1318, 64);
            pEm->mSpd_z = -14.814815f;
            pEm->mSpd_y = 11.606482f;
            pEm->mJump_flag = 1;
            pCtrl->mTask_rno1++;
        }
        pEm->mpMotion->mFlag |= 8;
        if (pObj) {
            em_com_attack_horming(pEm, pObj, -128);
        }
        break;
    case 4:
        wall_kick_fall(pEm);
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
        }
        if (pEm->mJump_flag) {
            pEm->mpMotion->mFlag |= 8;
        } else {
            com_wep_motion_set((classCHARACTER *)pEm);
            pEm->mpMotion->frame_add_set(1319, 64);
            pCtrl->mTask_rno1++;
            pEm->mNo_fall_damage_flag = 0;
        }
        break;
    case 5:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 10:
        wall_kick_fall(pEm);
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
        }
        if (pEm->mJump_flag) {
            pEm->mpMotion->mFlag |= 8;
        } else {
            com_wep_motion_set((classCHARACTER *)pEm);
            pEm->mpMotion->frame_add_set(1314, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 11:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
    com_attack_param_set((classCHARACTER *)pEm);
}

#endif
