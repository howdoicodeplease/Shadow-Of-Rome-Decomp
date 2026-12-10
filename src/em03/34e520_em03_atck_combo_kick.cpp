// Recovered from em03.cpp: em03_atck_combo_kick at 0x34e520, 1144 bytes.
// big10 clean C

#ifndef RECOVERED_EM03_ATCK_COMBO_KICK_CPP
#define RECOVERED_EM03_ATCK_COMBO_KICK_CPP

// Recovered from em03.cpp: em03_atck_combo_kick at 0x34e520.
#ifndef RECOVERED_em03_atck_combo_kick_CPP
#define RECOVERED_em03_atck_combo_kick_CPP

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x1f4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x50];
    short mTimer0;                  // +0x270
    short mTimer1;                  // +0x272
    unsigned char _pad_274[0x71d - 0x274];
    unsigned char mAttack_hit_flag; // +0x71d
};

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char m39;              // +0x39
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char _pad_633[0x69];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
};

extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

static inline int combo_next_check(classEMNPC_EX *pEm, int lvl, int no)
{
    if (lvl == 0 && (pEm->mAttack_hit_flag & 0xf0)) {
        return 1;
    }
    if (lvl >= no) {
        return 1;
    }
    return 0;
}

void em03_atck_combo_kick(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    int lvl = pCtrl->mpCurrent_param->m39;

    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mTimer0 = 3;
        pEm->mTimer1 = 0;
        pCtrl->mTask_rno1 = 1;
        pCtrl->mTask_rno2 = 0;
        pEm->mAttack_hit_flag &= 0xcf;
        thread_mask(pCtrl, 0);
    case 1:
        switch (pCtrl->mTask_rno2) {
        case 0:
            pEm->mCondition |= 0x80000000;
            com_attack_param_init(pEm, 0, pEm->mTimer1 % 3);
            com_wep_ex_motion_set(pEm, 0, 0);
            if (pEm->mTimer1 == 0) {
                pEm->mpMotion->set(((short)(int)pEm->mTimer1 % 3 + 51) | 0xa00, 64);
            } else {
                pEm->mpMotion->set(((short)(int)pEm->mTimer1 % 3 + 51) | 0xd0400, 64);
            }
            pCtrl->mTask_rno2++;
        case 1:
            if (frame_no_get(pEm->mpMotion, 0) >= 30) {
                if (--pEm->mTimer0 != 0) {
                    pEm->mTimer1++;
                    pCtrl->mTask_rno2 = 0;
                } else {
                    if ((lvl == 0 && (pEm->mAttack_hit_flag & 0xf0)) || lvl > 1) {
                        pEm->mAttack_hit_flag &= 0xcf;
                        pCtrl->mTask_rno1 = 2;
                    } else {
                        pCtrl->mTask_rno1 = 10;
                    }
                    pCtrl->mTask_rno2 = 0;
                }
            }
            break;
        }
        break;
    case 2:
        switch (pCtrl->mTask_rno2) {
        case 0:
            if (frame_no_get(pEm->mpMotion, 0) >= 38) {
                pEm->mpMotion->set(0x40336, 64);
                com_attack_param_init(pEm, 0, 3);
                pCtrl->mTask_rno2++;
            }
            break;
        case 1:
            if (frame_no_get(pEm->mpMotion, 0) >= 14) {
                if ((lvl == 0 && (pEm->mAttack_hit_flag & 0xf0)) || lvl > 2) {
                    pEm->mAttack_hit_flag &= 0xcf;
                    pCtrl->mTask_rno1 = 3;
                } else {
                    pCtrl->mTask_rno1 = 10;
                }
                pCtrl->mTask_rno2 = 0;
            }
            break;
        }
        break;
    case 3:
        switch (pCtrl->mTask_rno2) {
        case 0:
            com_attack_param_init(pEm, 0, 4);
            pEm->mpMotion->set(55, 64);
            pCtrl->mTask_rno2++;
        case 1:
            if (frame_no_get(pEm->mpMotion, 0) >= 49) {
                if ((lvl == 0 && (pEm->mAttack_hit_flag & 0xf0)) || lvl > 3) {
                    pEm->mAttack_hit_flag &= 0xcf;
                    pCtrl->mTask_rno1 = 4;
                } else {
                    pCtrl->mTask_rno1 = 10;
                }
                pCtrl->mTask_rno2 = 0;
            }
            break;
        }
        break;
    case 4:
        switch (pCtrl->mTask_rno2) {
        case 0:
            com_attack_param_init(pEm, 0, 5);
            pEm->mpMotion->set(1336, 64);
            pCtrl->mTask_rno2++;
        case 1:
            pCtrl->mTask_rno1 = 10;
            pCtrl->mTask_rno2 = 0;
            break;
        }
        break;
    case 10:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    com_attack_param_set(pEm);
    em_com_attack_horming(pEm, pCtrl->mpCharacter_target, 64);
}

#endif

#endif
