// Recovered from em03.cpp: em03_atck_wep_throw at 0x34d070, 1276 bytes.
// fable2 clean C

// Recovered from em03.cpp: em03_atck_wep_throw at 0x34d070, 1276 bytes.
// em03 weapon throw: throws the weapon of the right hand, or of the left
// hand when the right one is empty, with a body twist toward the target.

#ifndef RECOVERED_EM03_ATCK_WEP_THROW_CPP
#define RECOVERED_EM03_ATCK_WEP_THROW_CPP

class classOBJ_MODEL;

struct EMC_TASK_PARAM {
    unsigned char _pad_0[0x39];
    unsigned char m39;                  // +0x39
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int mot, int blend);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x551];
    unsigned char m551;                 // +0x551
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;           // +0x631
    unsigned char _pad_632[0x69c - 0x632];
    classOBJ_MODEL *mpTarget;           // +0x69c
    unsigned char _pad_6a0[0xb54 - 0x6a0];
    EMC_TASK_PARAM *mpParam;            // +0xb54
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                  // +0x02
    unsigned char _pad_3[0x20 - 3];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x4ca - 0x220];
    signed char mCarry_flag;            // +0x4ca
    unsigned char _pad_4cb[0x4e3 - 0x4cb];
    unsigned char mWep_motion_id[2];    // +0x4e3
    unsigned char _pad_4e5[0x504 - 0x4e5];
    float mSpd_x_throw;                 // +0x504
    float mSpd_z_throw;                 // +0x508
    short mDir_x_throw;                 // +0x50c
    unsigned char _pad_50e[0x514 - 0x50e];
    classOBJ_MODEL *mpTarget;           // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon[2];           // +0x51c
    unsigned char _pad_524[0x7c0 - 0x524];
    short mWep_chg_disable_timer;       // +0x7c0
};

extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_value_get(int);
extern "C" void throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void weapon_throw_dir_set(classEMNPC_EX *, classOBJ_MODEL *, classWEAPON *, int);
extern "C" void weapon_throw_spd_set(classEMNPC_EX *, classOBJ_MODEL *, classWEAPON *, float *, float *);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void com_motion_rate_set(classEMNPC_EX *, float, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, int);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

#define ABS(x) (((x) < 0) ? -(x) : (x))

void em03_atck_wep_throw(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    int dir;
    int mot_id;
    unsigned int motion1;

    mot_id = -1;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pEm->mpWeapon[0]) {
            mot_id = pEm->mWep_motion_id[0];
        } else if (pEm->mpWeapon[1]) {
            mot_id = pEm->mWep_motion_id[1];
        }
        pEm->mCondition |= 0x80000000UL;
        thread_mask(pCtrl, 0);
        switch (mot_id) {
        case 97:
            weapon_throw_dir_set(pEm, pEm->mpTarget, pEm->mpWeapon[0], 0);
            weapon_throw_spd_set(pEm, pEm->mpTarget, pEm->mpWeapon[0], &pEm->mSpd_x_throw, &pEm->mSpd_z_throw);
            dir = (short)(int)(FUN_0011f840(pEm->mSpd_x_throw, pEm->mSpd_z_throw) * 2048.0f / 3.1415927f) & 0xfff;
            if (dir < 2048) {
                motion1 = 79;
            } else {
                motion1 = 80;
            }
            com_wep_ex_motion_set(pEm, -1, 0);
            pEm->mpMotion->set(2638, 64);
            pEm->mpMotion->set(motion1 | 0xa00, 0x402);
            com_motion_rate_set(pEm, (float)ABS(Dir_value_get(dir)) / 512.0f, 2);
            pCtrl->mTask_rno1 = 1;
            break;
        case 102:
            weapon_throw_dir_set(pEm, pEm->mpTarget, pEm->mpWeapon[1], 0);
            weapon_throw_spd_set(pEm, pEm->mpTarget, pEm->mpWeapon[1], &pEm->mSpd_x_throw, &pEm->mSpd_z_throw);
            dir = (short)(int)(FUN_0011f840(pEm->mSpd_x_throw, pEm->mSpd_z_throw) * 2048.0f / 3.1415927f) & 0xfff;
            if (dir < 2048) {
                motion1 = 69;
            } else {
                motion1 = 70;
            }
            com_wep_ex_motion_set(pEm, -1, 0);
            pEm->mpMotion->set(2628, 64);
            pEm->mpMotion->set(motion1 | 0xa00, 0x402);
            com_motion_rate_set(pEm, (float)ABS(Dir_value_get(dir)) / 512.0f, 2);
            pCtrl->mTask_rno1 = 10;
            break;
        default:
            Human_motion_set(pEm, 10, 15, 64);
            Human_action_end(pEm, pCtrl);
            return;
        }
        break;
    case 1:
        if (pEm->mpWeapon[0]) {
            weapon_throw_spd_set(pEm, pEm->mpTarget, pEm->mpWeapon[0], &pEm->mSpd_x_throw, &pEm->mSpd_z_throw);
        }
        if (frame_no_get(pEm->mpMotion, 0) > 45) {
            if (pEm->mpWeapon[0]) {
                throw_param_set(pEm->mpWeapon[0], 0, pEm->mpTarget);
                pEm->mWep_chg_disable_timer = 0;
            }
            pCtrl->mTask_rno1++;
        }
        em_com_attack_horming(pEm, pCtrl->mpTarget, 64);
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            Human_motion_set(pEm, 10, 15, 64);
            Human_action_end(pEm, pCtrl);
        }
        break;
    case 10:
        if (pEm->mpWeapon[1]) {
            weapon_throw_spd_set(pEm, pEm->mpTarget, pEm->mpWeapon[1], &pEm->mSpd_x_throw, &pEm->mSpd_z_throw);
        }
        if (frame_no_get(pEm->mpMotion, 0) > 9) {
            if (pEm->mpWeapon[1]) {
                throw_param_set(pEm->mpWeapon[1], 1, pEm->mpTarget);
                pEm->mWep_chg_disable_timer = 0;
            }
            pCtrl->mTask_rno1++;
        }
        em_com_attack_horming(pEm, pCtrl->mpTarget, 64);
    case 11:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            Human_motion_set(pEm, 10, 15, 64);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    pEm->mCondition |= 0x800000000UL;
}

#endif
