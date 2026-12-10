// Recovered from em09.cpp: em09_atck_sitatuki at 0x301a70, 896 bytes.
// small clean C

// em09_atck_sitatuki at 0x301a70, 896 bytes.
// Downward stab at a fallen target for em09.  Without a stab-capable weapon
// it ends the action at once; otherwise it steps in, waits for the hit
// frame, plays the hit sound or marks a miss, then recovers.

#ifndef RECOVERED_EM09_ATCK_SITATUKI_CPP
#define RECOVERED_EM09_ATCK_SITATUKI_CPP

class classCHARACTER;
class classEMNPC_CORE;
class classEM_CTRLCODE;
class classENEMY_MAN;
class classHIT;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
};

struct HIT_WORK {
    unsigned char _pad_0[136];
    void *m88; // +0x88
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[1253];
    unsigned long m4e8; // +0x4e8
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[104];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[380];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[40];
    float mSpd_z; // +0x248
    unsigned char _pad_24c[720];
    classWEAPON *mpWeapon; // +0x51c
    unsigned char _pad_520[258];
    short mCom_attack_timer; // +0x622
    unsigned char _pad_624[20];
    classHIT *m638; // +0x638
    unsigned char _pad_63c[1];
    unsigned char mCom_attack_work_no; // +0x63d
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1; // +0x631
    unsigned char mTask_rno2; // +0x632
};

extern char DAT_004e7ce0 __attribute__((section(".data")));

extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" int atck_disable_entry(void *, classEMNPC_EX *, int, int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void Pos_set(classEMNPC_EX *, float, float, float);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void com_attack_param_set(classEMNPC_EX *);

void em09_atck_sitatuki(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classWEAPON *pWep = pEm->mpWeapon;
    HIT_WORK *pHit;

    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pWep != 0) {
            if (!(pWep->m4e8 & 0x4000000)) {
                Human_motion_set(pEm, 10, 10, 0);
                Human_action_end(pEm, pCtrl);
                pCtrl->mTask_rno1 = 7;
                return;
            }
        }
        else {
            Human_motion_set(pEm, 10, 10, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1 = 7;
            return;
        }
        atck_disable_entry(&DAT_004e7ce0, pEm, 2, 300);
        pEm->mCondition |= 0x80000000UL;
        com_attack_param_init(pEm, 1, 5);
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion_spline->set(0xa5c, 0x40);
        pEm->mSpd_z = 16.0f;
        thread_mask(pCtrl, 0);
        pCtrl->mTask_rno1++;
        pCtrl->mTask_rno2 = 0;
    case 1:
        Pos_set(pEm, 0.0f, 0.0f, pEm->mSpd_z);
        pEm->mSpd_z -= 1.0f;
        if (pEm->mSpd_z <= 0.0f) {
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (!(seq_get(pEm->mpMotion_spline, 0) & 0x80000000)) {
            break;
        }
        pCtrl->mTask_rno1++;
    case 3:
        pHit = get_hit_work_adr(pEm->m638, pEm->mCom_attack_work_no);
        if (pHit->m88 != 0) {
            se_call_setid_com(0x2e000600, (unsigned int)pEm, pWep->mGroup, pWep->mId, pEm->mPos, 0, 0, 0);
            pEm->mCom_attack_timer = frame_no_get(pEm->mpMotion_spline, 0);
            pCtrl->mTask_rno1++;
        }
        else if (!(seq_get(pEm->mpMotion_spline, 0) & 0x80000000)) {
            pEm->mCondition |= 0x100000000UL;
            se_call_setid_com(0x2e000600, (unsigned int)pEm, pWep->mGroup, pWep->mId, pEm->mPos, 0, 0, 0);
            pCtrl->mTask_rno1 += 2;
        }
        break;
    case 4:
        if (frame_no_get(pEm->mpMotion_spline, 0) >= pEm->mCom_attack_timer + 20) {
            pCtrl->mTask_rno1 += 2;
        }
        break;
    case 5:
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 60) {
            pEm->mpMotion_spline->set((motion_no_get(pEm->mpMotion_spline, 0) + 1) | 0x500, 0x40);
            pCtrl->mTask_rno1++;
        }
        break;
    case 6:
        if (pEm->mpMotion_spline->end_check(0)) {
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 7:
        return;
    }
    com_attack_param_set(pEm);
    pEm->mCondition |= 0x200000000UL;
}

#endif
