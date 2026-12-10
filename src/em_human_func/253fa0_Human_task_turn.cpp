// Recovered from em_human_func.cpp: Human_task_turn at 0x253fa0, 684 bytes.
// group3 clean C

#ifndef RECOVERED_HUMAN_TASK_TURN_CPP
#define RECOVERED_HUMAN_TASK_TURN_CPP

class classMOTION_SPLINE;

class classEMNPC_EX {
public:
    char pad0[0x90];
    float mPos[4];
    char pad1a[0xb2 - 0xa0];
    short mDir;
    char pad1b[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad2[0xa20 - 0x220];
    int ma20;
};

struct TASK_DATA {
    char pad0[0x26];
    short mSpd;
    unsigned char mType;
};

class classEM_CONTROLLER {
public:
    char pad0[0x630];
    unsigned char mTask_rno0;
    unsigned char mTask_rno1;
    char pad1[0x634 - 0x632];
    signed char m634;
    char pad2[0x63d - 0x635];
    signed char m63d;
    char pad3[0x812 - 0x63e];
    unsigned char m812;
    char pad4[0xb54 - 0x813];
    TASK_DATA *mpTask;
    char pad5[0xb68 - 0xb58];
    short mb68;
    char pad6[0xb73 - 0xb6a];
    signed char mb73;
    char pad7[0xb8f - 0xb74];
    unsigned char mb8f;
};

extern "C" int Dir_get__Fffff(float, float, float, float);
extern "C" int Dir_move__FPsss(short *, short, short);
extern "C" int Emc_env_com_turn_end_term_check__FP18classEM_CONTROLLER(classEM_CONTROLLER *);
extern "C" int Emc_env_com_turn_end_term_set__FP18classEM_CONTROLLER(classEM_CONTROLLER *);
extern "C" void Emc_env_com_turn_spd_set__FP18classEM_CONTROLLER(classEM_CONTROLLER *);
extern "C" void Human_motion_set__FP13classEMNPC_EXUiUiUi(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void Human_turn_type_set__FP13classEMNPC_EXP18classEM_CONTROLLER(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" int Human_wep_hand_check__FP13classEMNPC_EXP18classEM_CONTROLLER(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void com_attack_init__14classCHARACTERFiii(classEMNPC_EX *, int, int, int);
extern "C" int com_attack_move__14classCHARACTERFv(classEMNPC_EX *);
extern "C" int com_task_dst_pos_calc__18classEM_CONTROLLERFPf(classEM_CONTROLLER *, float *);
extern "C" void damage_arrow_regulate__15classEMNPC_COREFv(classEMNPC_EX *);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(classMOTION_SPLINE *, int, unsigned int);
extern "C" void thread_mask__16classEM_CTRLCODEFi(classEM_CONTROLLER *, int);
extern "C" void thread_unmask__16classEM_CTRLCODEFi(classEM_CONTROLLER *, int);

static inline int attack_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (com_attack_move__14classCHARACTERFv(pEm)) {
        frame_add_set__18classMOTION_SPLINEFiUi(pEm->mpMotion, 0, 0);
        thread_unmask__16classEM_CTRLCODEFi(pCtrl, 0);
        return 1;
    }
    return 0;
}

void Human_task_turn(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    float pos[4];
    int hand;

    if (pCtrl->m63d) {
        pEm->ma20 = -1;
        Human_turn_type_set__FP13classEMNPC_EXP18classEM_CONTROLLER(pEm, pCtrl);
        pCtrl->m63d = 0;
    }
    switch (pCtrl->mTask_rno0) {
    case 0:
        pEm->ma20 = -1;
        if ((hand = Human_wep_hand_check__FP13classEMNPC_EXP18classEM_CONTROLLER(pEm, pCtrl)) != 0) {
            com_attack_init__14classCHARACTERFiii(pEm, 31, hand - 1, 0);
            thread_mask__16classEM_CTRLCODEFi(pCtrl, 0);
            pCtrl->mTask_rno0 = 3;
            break;
        }
        if ((pCtrl->m634 != 0) == 0)
            break;
        damage_arrow_regulate__15classEMNPC_COREFv(pEm);
        Emc_env_com_turn_spd_set__FP18classEM_CONTROLLER(pCtrl);
        if (!Emc_env_com_turn_end_term_set__FP18classEM_CONTROLLER(pCtrl)) {
            Human_motion_set__FP13classEMNPC_EXUiUiUi(pEm, 0, 10, 80);
            pCtrl->m634 = 0;
            pCtrl->mTask_rno0 = 2;
            break;
        }
        Human_turn_type_set__FP13classEMNPC_EXP18classEM_CONTROLLER(pEm, pCtrl);
        pCtrl->m812 = 0;
        pCtrl->mb8f = 0;
        pCtrl->mTask_rno0 = 1;
    case 1:
        if (!Emc_env_com_turn_end_term_check__FP18classEM_CONTROLLER(pCtrl)) {
            Human_motion_set__FP13classEMNPC_EXUiUiUi(pEm, 0, 10, 80);
            pCtrl->mTask_rno0 = 2;
            break;
        }
        switch (pCtrl->mpTask->mType) {
        case 0:
            pEm->mDir += pCtrl->mpTask->mSpd;
            break;
        case 1:
            pEm->mDir -= pCtrl->mpTask->mSpd;
            break;
        case 3:
            switch (com_task_dst_pos_calc__18classEM_CONTROLLERFPf(pCtrl, pos)) {
            case 0:
                break;
            case 1:
                Dir_move__FPsss(&pEm->mDir, Dir_get__Fffff(pEm->mPos[0], pEm->mPos[2], pos[0], pos[2]), pCtrl->mpTask->mSpd);
                break;
            case 2:
                if (pCtrl->mb73 == 5)
                    Dir_move__FPsss(&pEm->mDir, pCtrl->mb68, pCtrl->mpTask->mSpd);
                break;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        if (attack_end(pEm, pCtrl))
            pCtrl->mTask_rno0 = 0;
        break;
    }
}

#endif
