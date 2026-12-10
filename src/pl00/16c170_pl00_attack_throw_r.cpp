// Recovered from pl00.cpp: pl00_attack_throw_r at 0x16c170, 980 bytes.
// group3 clean C

#ifndef RECOVERED_PL00_ATTACK_THROW_R_CPP
#define RECOVERED_PL00_ATTACK_THROW_R_CPP

// pl00_attack_throw_r at 0x16c170, 980 bytes (pl00.cpp).

#include "include/vu0.h"

class classOBJ_MODEL;
class classSAVEDATA { public: int gain_career(int, int); };

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void set(unsigned int, unsigned int);
    unsigned char motion_no_get(unsigned int);
    unsigned int frame_no_get(unsigned int);
};

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long mAttr;            // +0x4e8
    int throw_param_set(int, classOBJ_MODEL *);
};

class classPLAYER;

class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad1[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    char pad2[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad3[0x4ca - 0x220];
    signed char mCarry_flag;        // +0x4ca
    char pad4[0x504 - 0x4cb];
    float mSpd_y_throw;             // +0x504
    float mSpd_z_throw;             // +0x508
    char pad5[0x518 - 0x50c];
    classOBJ_MODEL *mpThrow;        // +0x518
    classWEAPON *mpWeapon[13];      // +0x51c
    char pad6[0x6c5 - 0x550];
    unsigned char mAttack_rno1;     // +0x6c5
    char pad7[0x6c9 - 0x6c6];
    unsigned char m6c9;             // +0x6c9
    char pad8[0x6cc - 0x6ca];
    unsigned int mAttack_ctrl_flag; // +0x6cc
    char pad9[0x6d8 - 0x6d0];
    classOBJ_MODEL *mpLockon;       // +0x6d8
    char pad10[0x6f0 - 0x6dc];
    sceVu0FVECTOR mLockon_pos;      // +0x6f0

    int weapon_throw_dir_set(float *, classWEAPON *, int);
    int weapon_throw_dir_set(classOBJ_MODEL *, classWEAPON *, int);
    int weapon_throw_spd_set(float *, classWEAPON *, float *, float *);
    int weapon_throw_spd_set(classOBJ_MODEL *, classWEAPON *, float *, float *);
    void com_wep_ex_motion_set(int, int);
    void com_motion_rate_set(float, unsigned int);
};

class classPLAYER : public classCHARACTER {
};

extern classSAVEDATA DAT_00551c00;

extern "C" float FUN_0011f840(float, float);
int Dir_value_get(int);
int Pl_wait_param_set(classPLAYER *, int);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int pl00_attack_throw_r(classPLAYER *pPl)
{
    classWEAPON *pWep = pPl->mpWeapon[0];
    int dir;
    unsigned int mot0;
    unsigned int mot1;
    int spd;
    int blend;
    unsigned int frame;
    unsigned long attr;

    pPl->mCondition |= 0x800000000UL;
    switch (pPl->mAttack_rno1) {
    case 0:
        pPl->mCondition |= 0x80000000UL;
        if (pPl->mpLockon)
            pPl->weapon_throw_dir_set(pPl->mLockon_pos, pWep, 32);
        else
            pPl->weapon_throw_dir_set(pPl->mpThrow, pWep, 32);
        dir = (short)(int)(2048.0f * FUN_0011f840(pPl->mSpd_y_throw, pPl->mSpd_z_throw) / 3.1415927f) & 0xfff;
        if (pPl->mCarry_flag == 0) {
            mot0 = 61;
            if (dir < 2048)
                mot1 = 66;
            else
                mot1 = 67;
        } else {
            mot0 = 203;
            if (dir < 2048)
                mot1 = 198;
            else
                mot1 = 204;
        }
        spd = 10;
        if (pPl->m6c9 == 0) {
            blend = 0;
        } else {
            spd = 5;
            blend = 15;
        }
        pPl->com_wep_ex_motion_set(1, 0);
        pPl->mpMotion->set(blend << 16 | (mot0 | spd << 8), 64);
        pPl->mpMotion->set(blend << 16 | (mot1 | spd << 8), 0x402);
        pPl->com_motion_rate_set((float)ABS(Dir_value_get(dir)) / 512.0f, 2);
        pPl->mAttack_rno1++;
        break;
    case 1:
        if (pPl->mpLockon)
            pPl->weapon_throw_spd_set(pPl->mLockon_pos, pWep, &pPl->mSpd_y_throw, &pPl->mSpd_z_throw);
        else
            pPl->weapon_throw_spd_set(pPl->mpThrow, pWep, &pPl->mSpd_y_throw, &pPl->mSpd_z_throw);
        if (pPl->mpMotion->motion_no_get(0) == 61) {
            attr = pWep->mAttr;
            if ((attr & 0x3ff) != 3) {
                if ((attr & 0x7000) == 0x2000)
                    frame = 28;
                else
                    frame = 32;
            } else {
                if ((attr & 0x7000) == 0x3000)
                    frame = 35;
                else
                    frame = 27;
            }
        } else {
            frame = 26;
        }
        if (pPl->mpMotion->frame_no_get(0) >= frame) {
            if (pWep) {
                pWep->throw_param_set(0, pPl->mpThrow);
                DAT_00551c00.gain_career(8, 1);
            }
            if (pPl->mpMotion->motion_no_get(0) != 61)
                se_call(0x1300050a, (unsigned int)pPl, pPl->mPos, 0, 0, 0);
            pPl->mAttack_rno1++;
        }
    case 2:
        if (pPl->mpMotion->end_check(2)) {
            if (!(pPl->mCondition & 0x8000000))
                Pl_wait_param_set(pPl, 0);
            pPl->mAttack_ctrl_flag = 0;
            return 1;
        }
        break;
    }
    return 0;
}

#endif
