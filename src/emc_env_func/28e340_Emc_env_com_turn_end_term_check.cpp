// Recovered from emc_env_func.cpp: Emc_env_com_turn_end_term_check at 0x28e340, 708 bytes.
// small clean C

// Emc_env_com_turn_end_term_check at 0x28e340, 708 bytes.

#ifndef RECOVERED_EMC_ENV_COM_TURN_END_TERM_CHECK_CPP
#define RECOVERED_EMC_ENV_COM_TURN_END_TERM_CHECK_CPP

#include "include/vu0.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x26];
    short mTurn_end_term_arg0; // +0x26
    unsigned char _pad_28[1];
    unsigned char mTurn_end_term_id; // +0x29
};

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[0x50];
    float m50; // +0x50
    float _pad_54;
    float m58; // +0x58
    float _pad_5c;
    short m60; // +0x60
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos_x; // +0x90
    float _pad_94;
    float mPos_z; // +0x98
    unsigned char _pad_9c[0x16];
    short mAng_y; // +0xb2
    unsigned char _pad_b4[0x68c];
    short m740; // +0x740
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x634];
    signed char mEmc_task_wait_flag; // +0x634
    unsigned char _pad_635[7];
    signed char mCtrl_env_type; // +0x63c
    unsigned char _pad_63d[3];
    classEMNPC_UNIT *mpCtrl_env_class; // +0x640
    unsigned char _pad_644[0x510];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
    unsigned char _pad_b58[0x10];
    short mTask_dst_ang; // +0xb68
    unsigned char _pad_b6a[6];
    short mTask_timer; // +0xb70

    int com_task_dst_pos_calc(float *pos);
};

extern short Dir_get(float, float, float, float);
extern int Dir_diff_get(int, int);

int Emc_env_com_turn_end_term_check(classEM_CONTROLLER *pCtrl)
{
    EMC_TASK_PARAM *pParam = pCtrl->mpCurrent_param;
    classEMNPC_UNIT *pUnit = pCtrl->mpCtrl_env_class;
    classEMNPC_CORE *pEm;
    sceVu0FVECTOR dst_pos;
    int dir;

    switch (pParam->mTurn_end_term_id) {
    case 0:
        break;
    case 1:
        if (pCtrl->mTask_timer <= 0) {
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        }
        pCtrl->mTask_timer--;
        break;
    case 2:
        switch (pCtrl->mCtrl_env_type) {
        case 0:
            pUnit->m60 += (short)(pParam->mTurn_end_term_arg0 > 0 ? pCtrl->mTask_timer : -pCtrl->mTask_timer);
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        case 1:
            pEm = (classEMNPC_CORE *)pUnit;
            pCtrl->mTask_timer -= (short)ABS(pParam->mTurn_end_term_arg0);
            if (pCtrl->mTask_timer <= 0) {
                if (pCtrl->mTask_timer < 0) {
                    pEm->mAng_y += (short)(pEm->mAng_y - pEm->m740 > 0 ? pCtrl->mTask_timer : -pCtrl->mTask_timer);
                }
                pCtrl->mEmc_task_wait_flag = 0;
                return 0;
            }
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
        if (!pCtrl->com_task_dst_pos_calc(dst_pos)) {
            pCtrl->mEmc_task_wait_flag = 0;
            break;
        }
        switch (pCtrl->mCtrl_env_type) {
        case 0:
            pUnit->m60 = Dir_get(pUnit->m50, pUnit->m58, dst_pos[0], dst_pos[2]);
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        case 1:
            pEm = (classEMNPC_CORE *)pUnit;
            dir = Dir_get(pEm->mPos_x, pEm->mPos_z, dst_pos[0], dst_pos[2]);
            if (ABS(Dir_diff_get(pEm->mAng_y, dir)) < pParam->mTurn_end_term_arg0) {
                pCtrl->mEmc_task_wait_flag = 0;
                return 0;
            }
            break;
        }
        break;
    case 8:
    case 9:
        switch (pCtrl->mCtrl_env_type) {
        case 0:
            pUnit->m60 = pCtrl->mTask_dst_ang;
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        case 1:
            pEm = (classEMNPC_CORE *)pUnit;
            if (ABS((pEm->mAng_y & 0xfff) - pCtrl->mTask_dst_ang) <= pParam->mTurn_end_term_arg0) {
                pCtrl->mEmc_task_wait_flag = 0;
                return 0;
            }
            break;
        }
        break;
    default:
        return -1;
    }
    return 1;
}

#endif
