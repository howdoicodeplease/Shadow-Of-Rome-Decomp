// Recovered from em00.cpp: em00_atck_morningstar_loop at 0x19cbf0, 668 bytes.
// big10 clean C

#ifndef RECOVERED_EM00_ATCK_MORNINGSTAR_LOOP_CPP
#define RECOVERED_EM00_ATCK_MORNINGSTAR_LOOP_CPP

// Recovered from em00.cpp: em00_atck_morningstar_loop at 0x19cbf0.
#ifndef RECOVERED_em00_atck_morningstar_loop_CPP
#define RECOVERED_em00_atck_morningstar_loop_CPP

class classWEAPON;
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
    unsigned char _pad_272[0x2aa];
    classWEAPON *mpWeapon;          // +0x51c
};

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char m39;              // +0x39
    unsigned char _pad_3a[2];
    int m3c;                        // +0x3c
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

extern int DAT_004e7ce0;
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" int atck_disable_entry(void *, classEMNPC_EX *, int, int);
extern "C" void atck_disable_time_add(void *, classEMNPC_EX *, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

void em00_atck_morningstar_loop(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->mpWeapon == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 1, 10);
        com_wep_ex_motion_set(pEm, -1, 0);
        pEm->mpMotion->set(2611, 64);
        pEm->mTimer0 = pCtrl->mpCurrent_param->m3c;
        atck_disable_entry(&DAT_004e7ce0, pEm, 1, 180);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_ex_motion_set(pEm, -1, 0);
            pEm->mpMotion->set(2612, 64);
            pCtrl->mTask_rno1 = 2;
            pCtrl->mTask_rno2 = 0;
        }
        break;
    case 2:
        if (pCtrl->mTask_rno2 && pEm->mpMotion->end_check(0)) {
            if (--pEm->mTimer0 <= 0) {
                com_wep_ex_motion_set(pEm, -1, 0);
                if (pCtrl->mpCurrent_param->m39 == 0) {
                    pEm->mpMotion->set(2613, 64);
                } else {
                    com_attack_param_init(pEm, 1, 11);
                    pEm->mpMotion->set(2614, 64);
                    atck_disable_time_add(&DAT_004e7ce0, pEm, 30);
                }
                pCtrl->mTask_rno1 = 3;
            } else {
                pCtrl->mTask_rno2 = 0;
            }
        } else {
            pCtrl->mTask_rno2 = 1;
        }
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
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
