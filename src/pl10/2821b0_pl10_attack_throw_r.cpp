// Recovered from pl10.cpp: pl10_attack_throw_r at 0x2821b0, 756 bytes.
// pl10_attack_throw_r; throw_l twin, mot1 = mot0 = 52

#ifndef RECOVERED_PL10_ATTACK_THROW_R_CPP
#define RECOVERED_PL10_ATTACK_THROW_R_CPP

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int mot, int blend);
    unsigned int frame_no_get(unsigned int no);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;                // +0x4e8
    void throw_param_set(int type, classOBJ_MODEL *pTarget);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x4ca - 0x220];
    signed char mCarry_flag;            // +0x4ca
    unsigned char _pad_4cb[0x504 - 0x4cb];
    float mSpd_x_throw;                 // +0x504
    float mSpd_z_throw;                 // +0x508
    unsigned char _pad_50c[0x518 - 0x50c];
    classOBJ_MODEL *mpTarget;           // +0x518
    classWEAPON *mpWeapon_r;            // +0x51c
    classWEAPON *mpWeapon;              // +0x520
    unsigned char _pad_524[0x6c5 - 0x524];
    unsigned char mAttack_rno1;         // +0x6c5
    unsigned char _pad_6c6[0x6cc - 0x6c6];
    int mAttack_ctrl_flag;              // +0x6cc
    unsigned char _pad_6d0[0x6d8 - 0x6d0];
    int mSight_flag;                    // +0x6d8
    unsigned char _pad_6dc[0x6f0 - 0x6dc];
    float mSight_pos[4];                // +0x6f0
    void weapon_throw_dir_set(float *pos, classWEAPON *pWep, int ofs);
    void weapon_throw_dir_set(classOBJ_MODEL *pTarget, classWEAPON *pWep, int ofs);
    void weapon_throw_spd_set(float *pos, classWEAPON *pWep, float *spd_x, float *spd_z);
    void weapon_throw_spd_set(classOBJ_MODEL *pTarget, classWEAPON *pWep, float *spd_x, float *spd_z);
    void com_wep_ex_motion_set(int a, int b);
    void com_motion_rate_set(float rate, unsigned int no);
};

class classPLAYER : public classCHARACTER {
};

extern "C" float FUN_0011f840(float, float);
int Dir_value_get(int);
void Wpb7_param_set(classCHARACTER *, classWEAPON *);

#define ABS(x) (((x) < 0) ? -(x) : (x))

unsigned int pl10_attack_throw_r(classPLAYER *pPl)
{
    classWEAPON *pWep;
    int dir;
    unsigned int mot0;
    unsigned int mot1;

    pWep = pPl->mpWeapon_r;
    pPl->mCondition |= 0x800000000UL;
    switch (pPl->mAttack_rno1) {
    case 0:
        pPl->mCondition |= 0x80000000UL;
        if (pPl->mSight_flag) {
            pPl->weapon_throw_dir_set(pPl->mSight_pos, pWep, 32);
        } else {
            pPl->weapon_throw_dir_set(pPl->mpTarget, pWep, 32);
        }
        dir = (short)(int)(FUN_0011f840(pPl->mSpd_x_throw, pPl->mSpd_z_throw) * 2048.0f / 3.1415927f) & 0xfff;
        if (pWep->mAttr & 0x1000000000000UL) {
            mot1 = mot0 = 52;
        } else if (pPl->mCarry_flag == 0) {
            mot0 = 61;
            if (dir < 2048) {
                mot1 = 66;
            } else {
                mot1 = 67;
            }
        } else {
            mot0 = 203;
            if (dir < 2048) {
                mot1 = 198;
            } else {
                mot1 = 204;
            }
        }
        pPl->com_wep_ex_motion_set(0, 0);
        pPl->mpMotion->set(mot0 | 0xa00, 64);
        pPl->mpMotion->set(mot1 | 0xa00, 0x402);
        pPl->com_motion_rate_set((float)ABS(Dir_value_get(dir)) / 512.0f, 2);
        pPl->mAttack_rno1++;
        break;
    case 1:
        if (pPl->mSight_flag) {
            pPl->weapon_throw_spd_set(pPl->mSight_pos, pWep, &pPl->mSpd_x_throw, &pPl->mSpd_z_throw);
        } else {
            pPl->weapon_throw_spd_set(pPl->mpTarget, pWep, &pPl->mSpd_x_throw, &pPl->mSpd_z_throw);
        }
        if (pPl->mpMotion->frame_no_get(0) >= 34) {
            if (pWep) {
                if (pWep->mAttr & 0x1000000000000UL) {
                    Wpb7_param_set(pPl, pWep);
                } else {
                    pWep->throw_param_set(0, pPl->mpTarget);
                }
            }
            pPl->mAttack_rno1++;
        }
    case 2:
        if (pPl->mpMotion->end_check(2)) {
            pPl->mAttack_ctrl_flag = 0;
            return 1;
        }
        break;
    }
    return 0;
}

#endif
