// Recovered from emc_env_func.cpp: Emc_env_com_move_end_check at 0x28eba0, 896 bytes.
// group3 clean C

// Recovered from emc_env_func.cpp: Emc_env_com_move_end_check at 0x28eba0, 896 bytes.
// End test of an enemy controller move task, picked by the move end term:
// reaching the destination (with or without the stop distance), a walk
// budget used up, an escape point within 10 units (starts the escape), or a
// route node reached (moves on to the next node). Returns 1 while moving,
// 0 when done (clearing the task wait flag), 2 when a new target was set and
// -1 for an unknown term.

#ifndef RECOVERED_EMC_ENV_COM_MOVE_END_CHECK_CPP
#define RECOVERED_EMC_ENV_COM_MOVE_END_CHECK_CPP

#include "include/vu0.h"

struct EMPLOT_EMR_NODE_WORK {
    unsigned char _pad_0[4];
    void *mpNext;                   // +0x4
};

class classENEMY_PLOT {
public:
    EMPLOT_EMR_NODE_WORK *emr_next_node_get(EMPLOT_EMR_NODE_WORK *pNode);
};

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[0x20];
    unsigned long mFlag;            // +0x20
    unsigned char _pad_28[0x50 - 0x28];
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0xc9c - 0x60];
    float mMove_spd;                // +0xc9c
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x73c - 0xa0];
    float mMove_spd;                // +0x73c
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x634];
    signed char mEmc_task_wait_flag; // +0x634
    unsigned char _pad_635[7];
    signed char mCtrl_env_type;     // +0x63c
    unsigned char _pad_63d[3];
    classEMNPC_UNIT *mpCtrl_env_class; // +0x640
    float mMove_dist;               // +0x644
    unsigned char _pad_648[0x69c - 0x648];
    int mEscape_ok;                 // +0x69c
    unsigned char _pad_6a0[0xb72 - 0x6a0];
    signed char mMove_end_term_id;  // +0xb72
    unsigned char _pad_b73[0xb78 - 0xb73];
    float mMove_rest;               // +0xb78
    unsigned char _pad_b7c[0xb88 - 0xb7c];
    signed char mMove_rest_flag;    // +0xb88
    unsigned char _pad_b89[0xb90 - 0xb89];
    EMPLOT_EMR_NODE_WORK *mpNode_next; // +0xb90
    EMPLOT_EMR_NODE_WORK *mpNode;   // +0xb94

    void com_task_stop_dist_calc_sub(void);
    int com_task_dst_pos_calc(float *pos);
    void escape_point_set(void);
    void task_dst_emr_node_set(EMPLOT_EMR_NODE_WORK *pNode);
};

extern classENEMY_PLOT DAT_00556a10;

int dst_pos_reach_check_sub(classEM_CONTROLLER *pCtrl, float *pos, int flag);

int Emc_env_com_move_end_check(classEM_CONTROLLER *pCtrl)
{
    classEMNPC_UNIT *pUnit;
    classEMNPC_CORE *pEm;
    EMPLOT_EMR_NODE_WORK *pNode;
    sceVu0FVECTOR my_pos;
    sceVu0FVECTOR dst_pos;

    pUnit = pCtrl->mpCtrl_env_class;
    switch (pCtrl->mMove_end_term_id) {
    case 0:
        break;
    case 1:
    case 10:
        pCtrl->com_task_stop_dist_calc_sub();
    case 4:
    case 5:
    case 11:
    case 13:
        if (!pCtrl->com_task_dst_pos_calc(dst_pos)) {
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        }
        if (dst_pos_reach_check_sub(pCtrl, dst_pos, 1)) {
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        }
        break;
    case 14:
        pCtrl->com_task_stop_dist_calc_sub();
    case 2:
    case 3:
        if (!pCtrl->com_task_dst_pos_calc(dst_pos)) {
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        }
        if (dst_pos_reach_check_sub(pCtrl, dst_pos, 0)) {
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        }
        break;
    case 9:
        pUnit->mFlag |= 0x2000000000000000;
        if (!pCtrl->com_task_dst_pos_calc(dst_pos)) {
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        }
        if (!pCtrl->mEscape_ok) {
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        }
        if (pCtrl->mMove_rest_flag) {
            if ((pCtrl->mMove_rest -= pCtrl->mMove_dist) <= 0.0f) {
                pCtrl->mEmc_task_wait_flag = 0;
                return 0;
            }
        }
        switch (pCtrl->mCtrl_env_type) {
        case 0:
            { classEMNPC_UNIT *p = pCtrl->mpCtrl_env_class; Vu0CopyVectorInPlace(my_pos, p->mPos); }
            break;
        case 1:
            { classEMNPC_CORE *p = (classEMNPC_CORE *)pCtrl->mpCtrl_env_class; Vu0CopyVectorSched(my_pos, p->mPos); }
            break;
        }
        if ((dst_pos[0] - my_pos[0]) * (dst_pos[0] - my_pos[0]) + (dst_pos[2] - my_pos[2]) * (dst_pos[2] - my_pos[2]) < 100.0f) {
            pCtrl->escape_point_set();
            return 2;
        }
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 21:
        if (!pCtrl->com_task_dst_pos_calc(dst_pos)) {
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        }
        if (dst_pos_reach_check_sub(pCtrl, dst_pos, 1)) {
            pCtrl->mEmc_task_wait_flag = 0;
            pCtrl->mpNode = pCtrl->mpNode_next;
            return 0;
        }
        break;
    case 20:
        if (!pCtrl->com_task_dst_pos_calc(dst_pos)) {
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        }
        if (dst_pos_reach_check_sub(pCtrl, dst_pos, 1)) {
            pCtrl->mpNode = pCtrl->mpNode_next;
            if (!pCtrl->mpNode) {
                pCtrl->mEmc_task_wait_flag = 0;
                return 0;
            }
            if (!pCtrl->mpNode->mpNext) {
                pCtrl->mEmc_task_wait_flag = 0;
                return 0;
            }
            if (!(pNode = DAT_00556a10.emr_next_node_get(pCtrl->mpNode))) {
                pCtrl->mEmc_task_wait_flag = 0;
                return 0;
            }
            pCtrl->task_dst_emr_node_set(pNode);
            return 2;
        }
        break;
    case 6:
        switch (pCtrl->mCtrl_env_type) {
        case 0:
            pCtrl->mMove_rest -= pUnit->mMove_spd;
            break;
        case 1:
            pEm = (classEMNPC_CORE *)pUnit;
            pCtrl->mMove_rest -= pEm->mMove_spd;
            break;
        }
        if (pCtrl->mMove_rest <= 0.0f) {
            pCtrl->mEmc_task_wait_flag = 0;
            return 0;
        }
        break;
    case 7:
    case 8:
    case 12:
    case 15:
    default:
        return -1;
    }
    return 1;
}

#endif
