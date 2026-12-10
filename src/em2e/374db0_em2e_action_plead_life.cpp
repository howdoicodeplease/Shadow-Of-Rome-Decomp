// Recovered from em2e.cpp: em2e_action_plead_life at 0x374db0, 1416 bytes.
// fable2 clean C

// Recovered from em2e.cpp: em2e_action_plead_life at 0x374db0, 1416 bytes.
// em2e begs for its life: throws its weapon away and kneels facing the
// player. If the player turns away while it kneels it grabs a weapon again
// (or gets up), and one branch has it throw the weapon at the target.

#ifndef RECOVERED_EM2E_ACTION_PLEAD_LIFE_CPP
#define RECOVERED_EM2E_ACTION_PLEAD_LIFE_CPP

class classWEAPON;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classCHR {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x90
};

struct EM2E_FREE {
    unsigned char _pad_0[0x31];
    unsigned char m31;                     // +0x31
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion;         // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                         // +0x270
    unsigned char _pad_272[0x4cd - 0x272];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x504 - 0x4ce];
    float m504;                            // +0x504
    float m508;                            // +0x508
    unsigned char _pad_50c[0x514 - 0x50c];
    classCHR * mpTarget;                   // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x739 - 0x524];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM2E_FREE mFree;                       // +0x9a0
};

extern classCHR * DAT_004e6e60;

extern "C" void throw_param_set(classWEAPON *, int, classCHR *);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void em_com_attack_ctrl_init(classEMNPC_EX *, int, int, int);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_value_get(int);
extern "C" void com_motion_rate_set(classEMNPC_EX *, int, float);
extern "C" void weapon_throw_dir_set(classEMNPC_EX *, classCHR *, classWEAPON *, int);
extern "C" void weapon_throw_spd_set(classEMNPC_EX *, classCHR *, classWEAPON *, float *, float *);
extern "C" int weapon_equip(classEMNPC_EX *, int, int, int, int, int, int);
extern "C" int Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);

#define ABS(x) ((x) < 0 ? -(x) : (x))

void em2e_action_plead_life(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;
    classCHR *pPl = DAT_004e6e60;
    classCHR *pTgt = 0;
    unsigned char flag;
    classWEAPON *pWep;
    int dir;
    int mot;

    if (pEm->mpTarget == 0) {
        pEm->mEmnpc_rno1 = 1;
        return;
    }
    flag = 0;
    switch (pEm->mRno3) {
    case 0:
        if (pEm->mpWeapon[1]) {
            throw_param_set(pEm->mpWeapon[1], -1, 0);
        }
        pFree->m31 = 0;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->set(2789, 64);
        pEm->mpTarget = pPl;
        se_call(0x232e0909, pEm, pEm->mPos, 0, 0, 0);
        pEm->mRno3++;
    case 1:
        pTgt = pEm->mpTarget;
        if (frame_no_get(pEm->mpMotion, 0) > 79) {
            flag = 1;
        }
        if (pEm->mpMotion->end_check(0)) {
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(2790, 64);
            pEm->mTimer0 = 5;
            pEm->mRno3++;
        }
        break;
    case 2:
        flag = 1;
        if (pEm->mTimer0) {
            if (pEm->mpMotion->end_check(0)) {
                pEm->mpMotion->set(2790, 64);
                pEm->mTimer0--;
            }
        }
        else {
            flag = 0;
            pEm->mpMotion->set(0x350f77, 64);
            frame_add_set(pEm->mpMotion, 256, 0);
            pEm->mRno3 = 10;
        }
        break;
    case 3:
        com_wep_ex_motion_set(pEm, 4, 111);
        pEm->mpMotion->set(0x50a26, 64);
        frame_add_set(pEm->mpMotion, 320, 0);
        se_call(0x222e090a, pEm, pEm->mPos, 0, 0, 0);
        pEm->mRno3++;
        break;
    case 4:
        if (pEm->mpMotion->end_check(0)) {
            com_wep_ex_motion_set(pEm, 1, 0);
            pEm->mpMotion->set(0x50a45, 64);
            pEm->mTimer0 = 0;
            pEm->mRno3++;
        }
        break;
    case 5:
        pEm->mCondition |= 0x800000000UL;
        pTgt = pEm->mpTarget;
        em_com_attack_ctrl_init(pEm, 18, 0, 0);
        com_wep_motion_set(pEm);
        dir = (short)(int)(2048.0f * FUN_0011f840(pEm->m504, pEm->m508) / 3.1415927f) & 0xfff;
        if (dir < 2048) {
            mot = 69;
        }
        else {
            mot = 70;
        }
        com_wep_ex_motion_set(pEm, -1, 0);
        pEm->mpMotion->set(1348, 64);
        pEm->mpMotion->set(mot | 0xa00, 1026);
        com_motion_rate_set(pEm, 2, (float)ABS(Dir_value_get(dir)) / 512.0f);
        pEm->mRno3++;
        break;
    case 6:
        pEm->mCondition |= 0x800000000UL;
        pTgt = pEm->mpTarget;
        if (frame_no_get(pEm->mpMotion, 0) > 10) {
            pWep = pEm->mpWeapon[1];
            weapon_throw_dir_set(pEm, pEm->mpTarget, pWep, 0);
            weapon_throw_spd_set(pEm, pEm->mpTarget, pEm->mpWeapon[1], &pEm->m504, &pEm->m508);
            throw_param_set(pWep, 0, pEm->mpTarget);
            pEm->mRno3 = 10;
        }
    case 10:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->mEmnpc_rno1 = 1;
        }
        break;
    }
    if (flag && (pEm->mpTarget->mCondition & 0x80000000UL)) {
        if (weapon_equip(pEm, 6, 0, 0, 1, 0, -1)) {
            pEm->mMuteki_flag = 105;
            pEm->mRno3 = 3;
        }
        else {
            pEm->mpMotion->set(0x50a77, 64);
            pEm->mRno3 = 10;
        }
    }
    else {
        if (pTgt) {
            Dir_move(&pEm->mDir_y, (short)Dir_get(pEm->mPos[0], pEm->mPos[2], pTgt->mPos[0], pTgt->mPos[2]), 128);
        }
        pEm->mCondition |= 0x1000000000000001UL;
    }
}

#endif
