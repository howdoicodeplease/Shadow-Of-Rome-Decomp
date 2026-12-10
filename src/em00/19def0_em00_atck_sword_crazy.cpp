// Recovered from em00.cpp: em00_atck_sword_crazy at 0x19def0, 660 bytes.
// group3 clean C

#ifndef RECOVERED_EM00_ATCK_SWORD_CRAZY_CPP
#define RECOVERED_EM00_ATCK_SWORD_CRAZY_CPP

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void motion_set(int frame, unsigned int blend);
    void frame_add_set(int add, unsigned int work_attr);
    unsigned int frame_no_get(unsigned int no);
};

struct EM_ATCK_DATA {
    unsigned char _pad_0[0x3c];
    int m3c;
};

class classEMNPC_CORE;

class classENEMY_MAN {
public:
    int atck_disable_entry(classEMNPC_CORE *, int, int);
    int atck_disable_time_add(classEMNPC_CORE *, int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x1f4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x50];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x2aa];
    void *mpWeapon;                 // +0x51c
    void com_wep_ex_motion_set(int, int);
    void com_wep_motion_set(void);
    void com_attack_param_set(void);
    void com_attack_param_init(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void em_com_attack_horming(classOBJ_MODEL *, int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

class classEM_CTRLCODE {
public:
    void thread_mask(int);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
    unsigned char _pad_633[0x69];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0x4b4];
    EM_ATCK_DATA *mpAtck;           // +0xb54
};

extern classENEMY_MAN DAT_004e7ce0;
void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

void em00_atck_sword_crazy(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->mpWeapon == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        pEm->com_attack_param_init(1, 11);
        pEm->com_wep_ex_motion_set(-1, 0);
        pEm->mpMotion->motion_set(2612, 64);
        DAT_004e7ce0.atck_disable_entry(pEm, 0, 120);
        pEm->mTimer0 = pCtrl->mpAtck->m3c;
        pCtrl->thread_mask(0);
        pCtrl->mTask_rno1++;
        pCtrl->mTask_rno2 = 0;
    case 1:
        switch (pCtrl->mTask_rno2) {
        case 0:
            if (pEm->mpMotion->frame_no_get(0) != 0) {
                pEm->com_attack_param_init(1, 12);
                pCtrl->mTask_rno2++;
                DAT_004e7ce0.atck_disable_time_add(pEm, 30);
            }
            break;
        case 1:
            if (pEm->mpMotion->frame_no_get(0) > 36) {
                pEm->com_attack_param_init(1, 13);
                DAT_004e7ce0.atck_disable_time_add(pEm, 30);
                pCtrl->mTask_rno2++;
            }
            break;
        }
        if (pCtrl->mTask_rno2 != 0 && pEm->mpMotion->end_check(0)) {
            pCtrl->mTask_rno2 = 0;
            if (--pEm->mTimer0 <= 0) {
                pEm->com_wep_ex_motion_set(-1, 0);
                pEm->mpMotion->motion_set(53, 64);
                pCtrl->mTask_rno1++;
            }
        }
        break;
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            pEm->com_wep_motion_set();
            pEm->mpMotion->frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    pEm->com_attack_param_set();
    pEm->em_com_attack_horming(pCtrl->mpCharacter_target, 128);
}

#endif
