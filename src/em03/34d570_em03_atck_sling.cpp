// Recovered from em03.cpp: em03_atck_sling at 0x34d570, 872 bytes.
// big10 clean C

#ifndef RECOVERED_EM03_ATCK_SLING_CPP
#define RECOVERED_EM03_ATCK_SLING_CPP

// Recovered from em03.cpp: em03_atck_sling at 0x34d570.
#ifndef RECOVERED_em03_atck_sling_CPP
#define RECOVERED_em03_atck_sling_CPP

class classOBJ_MODEL;
class classCHARACTER;

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
};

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
    unsigned char _pad_220[0x50c - 0x220];
    short mDir_x_throw;             // +0x50c
    unsigned char _pad_50e[6];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon[13];      // +0x51c
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
};

extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);
extern "C" int Dir_value_get(int);
extern "C" void com_motion_rate_set(classEMNPC_EX *, float, unsigned int);
extern "C" void weapon_throw_dir_set(classEMNPC_EX *, classOBJ_MODEL *, classWEAPON *, int);
extern "C" void Wp0f_param_set(int, classEMNPC_EX *, classOBJ_MODEL *);
extern "C" void life_set(classWEAPON *, int, int);

#define ABS(x) (((x) < 0) ? -(x) : (x))

void em03_atck_sling(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classOBJ_MODEL *pTgt;
    unsigned int mot;

    if (pEm->mpWeapon[1] == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        com_attack_param_init(pEm, -1, -1);
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion->set(2643, 64);
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(57, 64);
            pCtrl->mTask_rno1++;
        }
        pEm->mCondition &= ~0x40000000;
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion, 0) != 0) {
            break;
        }
        pEm->mCondition |= 0x80000000;
        if (pEm->mDir_x_throw < 2048) {
            mot = 69;
        } else {
            mot = 70;
        }
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion->set(1348, 0);
        pEm->mpMotion->set(mot | 0x500, 2);
        com_motion_rate_set(pEm, (float)ABS(Dir_value_get(pEm->mDir_x_throw)) / 512.0f, 2);
        pCtrl->mTask_rno1++;
    case 3:
        pTgt = pEm->mpTarget;
        weapon_throw_dir_set(pEm, pTgt, pEm->mpWeapon[1], 32);
        if (frame_no_get(pEm->mpMotion, 0) > 29) {
            Wp0f_param_set(pEm->mpWeapon[1]->mId == 14, pEm, pTgt);
            life_set(pEm->mpWeapon[1], 0, -1);
            pCtrl->mTask_rno1++;
        }
        if (pTgt) {
            em_com_attack_horming(pEm, pTgt, 64);
        }
    case 4:
        com_motion_rate_set(pEm, (float)ABS(Dir_value_get(pEm->mDir_x_throw)) / 512.0f, 2);
        pEm->mpMotion->end_check(2);
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
}

#endif

#endif
