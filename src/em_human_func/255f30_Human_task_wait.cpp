// Recovered from em_human_func.cpp: Human_task_wait at 0x255f30, 440 bytes.
// human wait task; needs an int-returning task_end_check inline (sltu) and the attack-end inline from 0x250260

// Human_task_wait  0x255f30  (440 bytes)
// Wait task for human enemies: sets up the wait type and destination, then
// keeps locked on until the wait ends; a weapon in hand turns the wait into
// an attack, after which the task restarts.

#ifndef RECOVERED_HUMAN_TASK_WAIT_CPP
#define RECOVERED_HUMAN_TASK_WAIT_CPP

class classMOTION_SPLINE {
public:
    void frame_add_set(int frame, unsigned int attr);
};

struct EMC_TASK_PARAM {
    unsigned char _pad_0[2];
    unsigned char mDst_type;        // +0x2
    unsigned char _pad_3[5];
    int mDst0;                      // +0x8
    int mDst1;                      // +0xc
    int mDst2;                      // +0x10
};

class classEM_CTRLCODE {
public:
    void thread_mask(int no);
    void thread_unmask(int no);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x630];
    unsigned char mTask_rno0;       // +0x630
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char mTask_rno3;       // +0x633
    signed char mTask_end;          // +0x634
    unsigned char _pad_635[0x63d - 0x635];
    signed char mTask_init;         // +0x63d
    unsigned char _pad_63e[0x812 - 0x63e];
    unsigned char m812;             // +0x812
    unsigned char _pad_813[0xb54 - 0x813];
    EMC_TASK_PARAM *mpParam;        // +0xb54
    unsigned char _pad_b58[0xb8f - 0xb58];
    unsigned char mb8f;             // +0xb8f

    int com_task_dst_set(int, int, int, int, int);
    int task_end_check() { return mTask_end != 0; }   // inline: retail tests the 0/1 result (sltu)
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0xa20 - 0x220];
    int mWait_type;                 // +0xa20

    void com_attack_init(int, int, int);
    int com_attack_move();
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void damage_arrow_regulate();
};

class classEMNPC_EX : public classEMNPC_CORE {
};

void Human_wait_type_set(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
void Human_wait_lockon(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
int Human_wep_hand_check(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
void Emc_env_com_wait_end_term_set(classEM_CONTROLLER *pCtrl);
int Emc_env_com_wait_end_term_check(classEM_CONTROLLER *pCtrl);

inline int Human_attack_end_check(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->com_attack_move()) {
        pEm->mpMot->frame_add_set(0, 0);
        pCtrl->thread_unmask(0);
        return 1;
    }
    return 0;
}

void Human_task_wait(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    EMC_TASK_PARAM *pParam;
    int type;

    pParam = pCtrl->mpParam;
    pEm->mCondition |= 0x41;
    if (pCtrl->mTask_init) {
        pEm->mWait_type = -1;
        Human_wait_type_set(pEm, pCtrl);
        pCtrl->com_task_dst_set(pParam->mDst_type, pParam->mDst0, pParam->mDst1, pParam->mDst2, 0);
        pCtrl->mTask_init = 0;
    }
    switch (pCtrl->mTask_rno0) {
    case 0:
        if (pCtrl->task_end_check()) {
            pEm->damage_arrow_regulate();
            pEm->mWait_type = -1;
            Human_wait_type_set(pEm, pCtrl);
            Emc_env_com_wait_end_term_set(pCtrl);
            type = Human_wep_hand_check(pEm, pCtrl);
            if (type) {
                pEm->com_attack_init(31, type - 1, 0);
                pCtrl->thread_mask(0);
                pCtrl->mTask_rno0 = 2;
                break;
            }
            pCtrl->com_task_dst_set(pParam->mDst_type, pParam->mDst0, pParam->mDst1, pParam->mDst2, 0);
            pCtrl->m812 = 0;
            pCtrl->mb8f = 0;
            pCtrl->mTask_rno0 = 1;
            pCtrl->mTask_rno1 = 0;
            pCtrl->mTask_rno2 = 0;
            pCtrl->mTask_rno3 = 0;
        } else {
            break;
        }
    case 1:
        Human_wait_lockon(pEm, pCtrl);
        Emc_env_com_wait_end_term_check(pCtrl);
        break;
    case 2:
        if (Human_attack_end_check(pEm, pCtrl)) {
            pCtrl->mTask_rno0 = 0;
        }
        break;
    }
}

#endif
