// Recovered from emc_env_func.cpp: Emc_env_com_turn_end_term_set at 0x28e610, 464 bytes.

#ifndef RECOVERED_EMC_ENV_COM_TURN_END_TERM_SET_CPP
#define RECOVERED_EMC_ENV_COM_TURN_END_TERM_SET_CPP

// Recovered from emc_env_func.cpp: Emc_env_com_turn_end_term_set at 0x28e610, 464 bytes.
// Sets the turn destination from the current task parameter's turn end
// term: a timer, the character or weapon target, the sound target, the
// initial position (with its area), a literal position, a literal or
// initial direction, or the next route node. Returns 0 when the needed
// target is missing, else 1.

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;
class classWEAPON;

struct EMPLOT_EMR_NODE_WORK {
    unsigned char _pad_0[0x20];
    sceVu0FVECTOR mPos;             // +0x20
};

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x29];
    unsigned char mTurn_end_term_id; // +0x29
    signed char emc_reserved5[2];
    int mTurn_end_term_arg0;        // +0x2c
    int mTurn_end_term_arg1;        // +0x30
    int mTurn_end_term_arg2;        // +0x34
};

union EMC_TASK_DESTINATION {
    float pos[4];
    struct {
        classOBJ_MODEL *pWork;      // +0x0
        void *pWork_adr;            // +0x4
        short ang;                  // +0x8
    } w;
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x69c];
    classWORK_CORE *mpCharacter_target;     // +0x69c
    unsigned char _pad_6a0[4];
    classWEAPON *mpWeapon_target;           // +0x6a4
    unsigned char _pad_6a8[0x28];
    sceVu0FVECTOR mSound_target;            // +0x6d0
    unsigned char _pad_6e0[0x140];
    sceVu0FVECTOR mInit_pos;                // +0x820
    short mInit_dir;                        // +0x830
    short mInit_area_no;                    // +0x832
    unsigned char _pad_834[0x320];
    EMC_TASK_PARAM *mpCurrent_param;        // +0xb54
    unsigned char _pad_b58[8];
    EMC_TASK_DESTINATION mTask_dst;         // +0xb60
    short mTask_timer;                      // +0xb70
    signed char mTask_dst_id;               // +0xb72
    signed char mTask_dst_type;             // +0xb73
    int mTask_dst_area_no;                  // +0xb74
    unsigned char _pad_b78[0x1c];
    EMPLOT_EMR_NODE_WORK *mpEmr_current_node; // +0xb94
};

extern int DAT_00556a10 __attribute__((section(".data")));
extern "C" EMPLOT_EMR_NODE_WORK *emr_next_node_get(void *, EMPLOT_EMR_NODE_WORK *);

int Emc_env_com_turn_end_term_set(classEM_CONTROLLER *pCtrl)
{
    EMC_TASK_PARAM *pParam = pCtrl->mpCurrent_param;
    EMPLOT_EMR_NODE_WORK *pNode;

    pCtrl->mTask_dst.w.pWork = 0;
    pCtrl->mTask_dst.w.pWork_adr = 0;
    switch (pParam->mTurn_end_term_id) {
    case 0:
        break;
    case 1:
    case 2:
        pCtrl->mTask_timer = pParam->mTurn_end_term_arg0;
        break;
    case 3:
        if (pCtrl->mpCharacter_target != 0) {
            pCtrl->mTask_dst.w.pWork_adr = &pCtrl->mpCharacter_target;
            pCtrl->mTask_dst_type = 3;
            break;
        }
        return 0;
    case 4:
        if (pCtrl->mpWeapon_target != 0) {
            pCtrl->mTask_dst.w.pWork_adr = &pCtrl->mpWeapon_target;
            pCtrl->mTask_dst_type = 3;
            break;
        }
        return 0;
    case 5:
        sceVu0CopyVector(pCtrl->mTask_dst.pos, pCtrl->mSound_target);
        pCtrl->mTask_dst_type = 1;
        break;
    case 6:
        sceVu0CopyVector(pCtrl->mTask_dst.pos, pCtrl->mInit_pos);
        pCtrl->mTask_dst_area_no = pCtrl->mInit_area_no;
        pCtrl->mTask_dst_type = 1;
        break;
    case 7:
        pCtrl->mTask_dst.pos[0] = pParam->mTurn_end_term_arg0;
        pCtrl->mTask_dst.pos[1] = pParam->mTurn_end_term_arg1;
        pCtrl->mTask_dst.pos[2] = pParam->mTurn_end_term_arg2;
        pCtrl->mTask_dst.pos[3] = 1.0f;
        pCtrl->mTask_dst_type = 1;
        break;
    case 8:
        pCtrl->mTask_dst.w.ang = pParam->mTurn_end_term_arg0 & 0xfff;
        pCtrl->mTask_dst_type = 5;
        break;
    case 9:
        pCtrl->mTask_dst.w.ang = pCtrl->mInit_dir & 0xfff;
        pCtrl->mTask_dst_type = 5;
        break;
    case 10:
        if (pCtrl->mpEmr_current_node != 0) {
            pNode = emr_next_node_get(&DAT_00556a10, pCtrl->mpEmr_current_node);
            if (pNode == 0) pNode = pCtrl->mpEmr_current_node;
            sceVu0CopyVector(pCtrl->mTask_dst.pos, pNode->mPos);
            pCtrl->mTask_dst_type = 1;
            break;
        }
        return 0;
    default:
        return 0;
    }
    return 1;
}

#endif
