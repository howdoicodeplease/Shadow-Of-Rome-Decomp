// Recovered from em_human_func.cpp: Human_task_action at 0x253be0, 636 bytes.
// small clean C

// Human_task_action  0x253be0  (636 bytes)
// Controller task "action" for human enemies. Step 0 counterattacks with the
// weapon in hand (unless an arrow action is pending), otherwise, when the
// task is requested, sets up the action end terms and moves to step 1.
// Step 1 runs the action (each hook gets the action number): below 64 to the enemy's own action
// hook or the shared action table, 64-127 to the sub action hook and 128
// and up to the extra action hook; the task ends when the end terms are
// met. Step 2 waits for the counterattack to end.

#ifndef RECOVERED_HUMAN_TASK_ACTION_CPP
#define RECOVERED_HUMAN_TASK_ACTION_CPP

class classMOTION_SPLINE {
public:
    void frame_add_set(int frame, unsigned int attr);
};

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x38];
    unsigned char mAction_no;       // +0x38
};

class classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x630];
    unsigned char mTask_rno;        // +0x630
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char mTask_rno3;       // +0x633
    signed char mTask_req;          // +0x634
    unsigned char _pad_635[0x63d - 0x635];
    signed char mTask_init;         // +0x63d
    unsigned char _pad_63e[0x698 - 0x63e];
    unsigned char m698;             // +0x698
    unsigned char _pad_699[0x812 - 0x699];
    signed char mArrow_flag;        // +0x812
    unsigned char _pad_813[0xb54 - 0x813];
    EMC_TASK_PARAM *mpTask_param;   // +0xb54
    unsigned char _pad_b58[0xb8f - 0xb58];
    unsigned char mb8f;             // +0xb8f
    void thread_mask(int no);
    void thread_unmask(int no);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    int arrow_action_check(unsigned int);
    int action_end_term_check();
};

class classEMNPC_EX;

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mAttr;            // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0x4c9 - 0x220];
    unsigned char m4c9;             // +0x4c9
    unsigned char _pad_4ca[0xa08 - 0x4ca];
    void (*mpAction)(classEMNPC_EX *, classEM_CONTROLLER *, int);                 // +0xa08
    void (*mpSub_action)(classEMNPC_EX *, classEM_CONTROLLER *, int);      // +0xa0c
    void (*mpEx_action)(classEMNPC_EX *, classEM_CONTROLLER *, int);       // +0xa10
    unsigned char _pad_a14[0xa20 - 0xa14];
    int ma20;                       // +0xa20

    void com_attack_init(int, int, int);
    int com_attack_move();
};

class classEMNPC_CORE : public classCHARACTER {
};

class classEMNPC_EX : public classEMNPC_CORE {
};

int Human_wep_hand_check(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
int Emc_env_com_action_end_term_set(classEM_CONTROLLER *pCtrl);

extern void (*DAT_00459010[])(classEMNPC_EX *, classEM_CONTROLLER *, int);

inline int Human_attack_end_check(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->com_attack_move()) {
        pEm->mpMot->frame_add_set(0, 0);
        pCtrl->thread_unmask(0);
        return 1;
    }
    return 0;
}

void Human_task_action(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    EMC_TASK_PARAM *pParam;
    int type;

    pParam = pCtrl->mpTask_param;
    if (pCtrl->mTask_init) {
        pCtrl->mTask_rno1 = 0;
        pCtrl->mTask_rno2 = 0;
        pCtrl->mTask_rno3 = 0;
        pCtrl->mTask_init = 0;
    }
    switch (pCtrl->mTask_rno) {
    case 0:
        if ((type = Human_wep_hand_check(pEm, pCtrl)) != 0 &&
            (!pCtrl->arrow_action_check(pParam->mAction_no) || !pCtrl->mArrow_flag)) {
            pEm->com_attack_init(31, type - 1, 0);
            pCtrl->thread_mask(0);
            Human_attack_end_check(pEm, pCtrl);
            pCtrl->mArrow_flag = 0;
            pCtrl->mTask_rno = 2;
            break;
        }
        if ((pCtrl->mTask_req != 0) == 0)
            break;
        pEm->ma20 = -1;
        pCtrl->m698 = 0;
        Emc_env_com_action_end_term_set(pCtrl);
        pCtrl->mArrow_flag = 0;
        pCtrl->mb8f = 0;
        pCtrl->mTask_rno = 1;
    case 1:
        if (pParam->mAction_no < 64) {
            if (pEm->mpAction)
                pEm->mpAction(pEm, pCtrl, pParam->mAction_no);
            else
                DAT_00459010[pParam->mAction_no](pEm, pCtrl, pParam->mAction_no);
        } else if (pParam->mAction_no < 128) {
            if (pEm->mpSub_action)
                pEm->mpSub_action(pEm, pCtrl, pParam->mAction_no - 64);
        } else {
            pEm->m4c9 = 0;
            if (pEm->mpEx_action)
                pEm->mpEx_action(pEm, pCtrl, pParam->mAction_no - 128);
            pEm->mAttr |= 0x40000000;
        }
        if (pCtrl->action_end_term_check())
            pCtrl->mTask_req = 0;
        break;
    case 2:
        if (Human_attack_end_check(pEm, pCtrl))
            pCtrl->mTask_req = 0;
        break;
    }
}

#endif
