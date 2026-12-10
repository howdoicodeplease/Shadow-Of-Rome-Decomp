// Recovered from npc01.cpp: Npc01_action_confuse at 0x278cb0, 544 bytes.
// group3 clean C

#ifndef RECOVERED_NPC01_ACTION_CONFUSE_CPP
#define RECOVERED_NPC01_ACTION_CONFUSE_CPP

typedef float FVECTOR[4] __attribute__((aligned(16)));

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void motion_set(int frame, unsigned int blend);
    void frame_add_set(int add, unsigned int work_attr);
};

struct EMC_TASK_PARAM {
    unsigned char pad0[21];
    unsigned char mDst_type;    // +0x15
    unsigned char pad16[2];
    int mDst0;                  // +0x18
    int mDst1;                  // +0x1c
    int mDst2;                  // +0x20
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x775 - 0x220];
    signed char mHead_move_mask_flag; // +0x775
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1; // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    unsigned char m698;
    unsigned char _pad_699[0xb54 - 0x699];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
    unsigned char _pad_b58[0xb74 - 0xb58];
    int mTask_dst_area_no; // +0xb74
    int com_task_dst_set(int, int, int, int, int);
    int com_task_dst_pos_calc(float *);
};

int Human_dst_away_check(classEMNPC_EX *, classEM_CONTROLLER *, float *, float *);
int Human_move_approach_core(classEMNPC_EX *, classEM_CONTROLLER *, float *, int, float *, int);
int Human_move_approach_core_init(classEMNPC_EX *, classEM_CONTROLLER *, float *, int);

void Npc01_action_confuse(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    EMC_TASK_PARAM *pParam = pCtrl->mpCurrent_param;
    FVECTOR pos;
    FVECTOR tmp;

    pNpc->mHead_move_mask_flag = 1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        pNpc->mpMotion_spline->motion_set(2592, 64);
        pCtrl->com_task_dst_set(pParam->mDst_type, pParam->mDst0, pParam->mDst1, pParam->mDst2, 0);
        switch (pCtrl->com_task_dst_pos_calc(pos)) {
        case 0:
            pCtrl->m698 = 1;
            return;
        case 1:
            Human_dst_away_check(pNpc, pCtrl, pos, pos);
            Human_move_approach_core_init(pNpc, pCtrl, pos, pCtrl->mTask_dst_area_no);
            break;
        case 2:
            Human_dst_away_check(pNpc, pCtrl, pos, pos);
            break;
        }
        pCtrl->mTask_rno1++;
    case 1:
        switch (pCtrl->com_task_dst_pos_calc(pos)) {
        case 0:
            pCtrl->mTask_rno1 = 2;
            return;
        case 1:
            Human_dst_away_check(pNpc, pCtrl, pos, pos);
            if (Human_move_approach_core(pNpc, pCtrl, pos, pCtrl->mTask_dst_area_no, tmp, 0)) {
                pCtrl->mTask_rno1 = 2;
            }
            break;
        case 2:
            Human_dst_away_check(pNpc, pCtrl, pos, pos);
            break;
        }
        if (pNpc->mpMotion_spline->end_check(0)) {
            pNpc->mpMotion_spline->frame_add_set(0, 0);
            pCtrl->m698 = 1;
            pCtrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        pNpc->mpMotion_spline->frame_add_set(0, 0);
        pCtrl->m698 = 1;
        break;
    }
}

#endif
