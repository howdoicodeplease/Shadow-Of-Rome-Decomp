// Recovered from em00.cpp: em00_atck_wep_throw at 0x19bfb0, 1252 bytes.
// fable2 clean C

// Recovered from em00.cpp: em00_atck_wep_throw at 0x19bfb0, 1252 bytes.
// em00 weapon throw: a carried object is heaved, a one-hand weapon is thrown
// with a body twist toward the target, a spear type is thrown straight.

#ifndef RECOVERED_EM00_ATCK_WEP_THROW_CPP
#define RECOVERED_EM00_ATCK_WEP_THROW_CPP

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
    unsigned char mWep_motion_id;       // +0x4e3
    unsigned char _pad_4e4[0x504 - 0x4e4];
    float mSpd_x_throw;                 // +0x504
    float mSpd_z_throw;                 // +0x508
    short mDir_x_throw;                 // +0x50c
    unsigned char _pad_50e[0x514 - 0x50e];
    classOBJ_MODEL *mpTarget;           // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon;              // +0x51c
    unsigned char _pad_520[0x7c0 - 0x520];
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

void em00_atck_wep_throw(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classWEAPON *pWep;
    int dir;
    unsigned int motion1;

    pEm->mCondition |= 0x800000000UL;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (!pEm->mpWeapon) {
            Human_motion_set(pEm, 10, 10, 64);
            Human_action_end(pEm, pCtrl);
            return;
        }
        pEm->mCondition |= 0x80000000UL;
        thread_mask(pCtrl, 0);
        if (pEm->mCarry_flag) {
            pEm->mpMotion->set(2758, 64);
            pCtrl->mTask_rno1 = 20;
            break;
        }
        switch (pEm->mWep_motion_id) {
        case 17:
            weapon_throw_dir_set(pEm, pEm->mpTarget, pEm->mpWeapon, 0);
            weapon_throw_spd_set(pEm, pEm->mpTarget, pEm->mpWeapon, &pEm->mSpd_x_throw, &pEm->mSpd_z_throw);
            dir = (short)(int)(FUN_0011f840(pEm->mSpd_x_throw, pEm->mSpd_z_throw) * 2048.0f / 3.1415927f) & 0xfff;
            if (dir < 2048) {
                motion1 = 66;
            } else {
                motion1 = 67;
            }
            com_wep_ex_motion_set(pEm, -1, 0);
            pEm->mpMotion->set(2621, 64);
            pEm->mpMotion->set(motion1 | 0xa00, 0x402);
            com_motion_rate_set(pEm, (float)ABS(Dir_value_get(dir)) / 512.0f, 2);
            pCtrl->mTask_rno1 = 1;
            break;
        case 18:
            pEm->mDir_x_throw = 0;
            weapon_throw_spd_set(pEm, pEm->mpTarget, pEm->mpWeapon, &pEm->mSpd_x_throw, &pEm->mSpd_z_throw);
            pEm->mpMotion->set(2621, 64);
            pCtrl->mTask_rno1 = 10;
            break;
        default:
            Human_motion_set(pEm, 10, 15, 64);
            Human_action_end(pEm, pCtrl);
            return;
        }
        break;
    case 1:
        weapon_throw_spd_set(pEm, pEm->mpTarget, pEm->mpWeapon, &pEm->mSpd_x_throw, &pEm->mSpd_z_throw);
        if (frame_no_get(pEm->mpMotion, 0) > 30) {
            if (pEm->mpWeapon) {
                throw_param_set(pEm->mpWeapon, 0, pEm->mpTarget);
                pEm->mWep_chg_disable_timer = 0;
            }
            pCtrl->mTask_rno1++;
        }
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    case 10:
        weapon_throw_spd_set(pEm, pEm->mpTarget, pEm->mpWeapon, &pEm->mSpd_x_throw, &pEm->mSpd_z_throw);
        if (frame_no_get(pEm->mpMotion, 0) > 45) {
            if (pEm->mpWeapon) {
                throw_param_set(pEm->mpWeapon, 0, pEm->mpTarget);
                pEm->mWep_chg_disable_timer = 0;
            }
            pCtrl->mTask_rno1++;
        }
    case 11:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    case 20:
        if (pEm->mpWeapon) {
            weapon_throw_spd_set(pEm, pEm->mpTarget, pEm->mpWeapon, &pEm->mSpd_x_throw, &pEm->mSpd_z_throw);
        }
        if (frame_no_get(pEm->mpMotion, 0) > 44) {
            pWep = pEm->mpWeapon;
            if (pWep) {
                throw_param_set(pWep, 0, pEm->mpTarget);
                if (pEm->mId == 32 && pCtrl->mpParam->m39) {
                    pWep->m551 = 2;
                }
                pEm->mWep_chg_disable_timer = 0;
            }
            pCtrl->mTask_rno1++;
        }
    case 21:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_motion_set(pEm);
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    em_com_attack_horming(pEm, pCtrl->mpTarget, 64);
}

#endif
