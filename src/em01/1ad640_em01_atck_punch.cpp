// Recovered from em01.cpp: em01_atck_punch at 0x1ad640, 628 bytes.
// group2: from em01_atck_knife header; nested switch on m38-128

// em01_atck_punch at 0x1ad640, 628 bytes.

#ifndef RECOVERED_EM01_ATCK_PUNCH_CPP
#define RECOVERED_EM01_ATCK_PUNCH_CPP

class classMOTION_SPLINE {
public:
    void frame_add_set(int, unsigned int);
    unsigned int frame_no_get(unsigned int);
};
class classWORK {
public:
    char pad0[0x38];
    unsigned char m38;
    unsigned char m39;
};
class classEM_CTRLCODE {
public:
    void thread_mask(int);
};
class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    unsigned char m632;
    char pad1[0xb54 - 0x633];
    classWORK *mB54;
};
struct HUMAN_TGT {
    char pad0[0x4e8];
    unsigned long m4e8;
};
class classEMNPC_CORE {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad220[0x270 - 0x220];
    short m270;
    char pad1[0x51c - 0x272];
    HUMAN_TGT *m51c;
    int m520;
    char pad524[0x64f - 0x524];
    signed char m64f;
    char pad650[0x71d - 0x650];
    unsigned char m71d;
    void em_com_attack_ctrl_init(int, int, int);
    void em_com_attack_prepare();
    int em_com_attack_ctrl();
};
class classEMNPC_EX : public classEMNPC_CORE {
};
class classENEMY_MAN {
public:
    void atck_disable_entry(classEMNPC_CORE *, int, int);
    void atck_disable_time_add(classEMNPC_CORE *, int);
};
extern classENEMY_MAN DAT_004e7ce0;
int Human_wep_attack_possible_check(classEMNPC_EX *, classEM_CONTROLLER *, int);
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

int Human_hand_attack_possible_check(classEMNPC_EX *, classEM_CONTROLLER *, int);
void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

void em01_atck_punch(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    HUMAN_TGT *p;

    switch (pCtrl->mTask_rno1) {
    case 0:
        switch (pCtrl->mB54->m38 - 128) {
        case 0:
            if (!Human_hand_attack_possible_check(pEm, pCtrl, 0) || pEm->m51c) {
                Human_action_end(pEm, pCtrl);
                return;
            }
            pEm->em_com_attack_ctrl_init(0, 0, 0);
            DAT_004e7ce0.atck_disable_entry(pEm, 0, 30);
            break;
        case 16:
            if (!Human_hand_attack_possible_check(pEm, pCtrl, 1) || pEm->m520) {
                Human_action_end(pEm, pCtrl);
                return;
            }
            pEm->em_com_attack_ctrl_init(1, 0, 0);
            DAT_004e7ce0.atck_disable_entry(pEm, 0, 30);
            break;
        case 25:
            if (!Human_wep_attack_possible_check(pEm, pCtrl, 1))
                return;
            pEm->em_com_attack_ctrl_init(16, 0, 0);
            break;
        case 32:
            p = pEm->m51c;
            if (p && !(p->m4e8 & 0x4000000)) {
                Human_motion_set(pEm, 10, 10, 0);
                Human_action_end(pEm, pCtrl);
                pCtrl->mTask_rno1 = 2;
            } else {
                pEm->em_com_attack_ctrl_init(21, 0, 0);
                DAT_004e7ce0.atck_disable_entry(pEm, 2, 300);
            }
            break;
        }
        pCtrl->thread_mask(0);
        pCtrl->mTask_rno1++;
        pCtrl->m632 = 0;
    case 1:
        pEm->em_com_attack_prepare();
        if (pEm->em_com_attack_ctrl()) {
            pEm->mpMotion->frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        break;
    }
}

#endif
