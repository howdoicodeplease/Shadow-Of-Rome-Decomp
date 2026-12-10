// Recovered from em31.cpp: em31_special_weapon_supply at 0x3a5870, 2200 bytes.
// fable2 clean C

// Recovered from em31.cpp: em31_special_weapon_supply at 0x3a5870, 2200 bytes.
// em31 walks the route to the weapon rack, equips the supply weapons, walks
// back and throws one to its target.

#ifndef RECOVERED_EM31_SPECIAL_WEAPON_SUPPLY_CPP
#define RECOVERED_EM31_SPECIAL_WEAPON_SUPPLY_CPP

#include "include/vu0.h"

struct EMPLOT_EMR_NODE_WORK {
    unsigned short mType;
    char pad0[0x20 - 2];
    float mPos[4];                  // +0x20
};

class classENEMY_PLOT;
class classWEAPON;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
};

class classEMNPC_CORE {
public:
    char pad0[2];
    unsigned char mId;
    char pad1[0x20 - 3];
    unsigned long mCondition;       // +0x20
    unsigned long mCondition2;      // +0x28
    unsigned long m30;              // +0x30
    char pad2[0x90 - 0x38];
    float mPos[4];                  // +0x90
    char pad3[0xb2 - 0xa0];
    short mRot_y;                   // +0xb2
    char pad4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad5[0x4cd - 0x220];
    signed char mMuteki_flag;       // +0x4cd
    char pad6[0x504 - 0x4ce];
    float mThrow_spd;               // +0x504
    float mThrow_spd_y;             // +0x508
    char pad7[0x51c - 0x50c];
    classWEAPON *mpWeapon[3];       // +0x51c
    char pad8[0x730 - 0x528];
    signed char mAdj_off_flag;      // +0x730
    char pad9[0x73b - 0x731];
    unsigned char mRno3;            // +0x73b
    char pad10[0x9ef - 0x73c];
    unsigned char m9ef;
};

class classWEAPON {
public:
    char pad0[2];
    unsigned char mId;
    char pad1[0x395 - 3];
    unsigned char m395;
};

struct EM31_WORK {
    char pad0[4];
    short mTimer;                   // +4
    char pad1[2];
    unsigned char m8;
    char pad2[0x1c - 9];
    classEMNPC_CORE *mpTarget;       // +0x1c
    char pad3[0x28 - 0x20];
    EMPLOT_EMR_NODE_WORK *mpNode;   // +0x28
    char pad4[0x4e - 0x2c];
    unsigned char m4e;
};

extern EM31_WORK *DAT_004b1f4c __attribute__((section(".sdata")));
extern classENEMY_PLOT DAT_00556a10;

extern "C" {
EMPLOT_EMR_NODE_WORK *emr_near_node_get(classENEMY_PLOT *, float *, int);
EMPLOT_EMR_NODE_WORK *emr_next_node_get(classENEMY_PLOT *, EMPLOT_EMR_NODE_WORK *);
EMPLOT_EMR_NODE_WORK *emr_prev_node_get(classENEMY_PLOT *, EMPLOT_EMR_NODE_WORK *, int);
EMPLOT_EMR_NODE_WORK *emr_node_get(classENEMY_PLOT *, int, int);
void com_wep_ex_motion_set(classEMNPC_CORE *, int, int);
void com_wep_motion_set(classEMNPC_CORE *);
float Vu0_distance(float *, float *);
short Dir_get(float, float, float, float);
void Dir_move(short *, short, short);
classWEAPON *weapon_equip(classEMNPC_CORE *, int, int, int, int, int, int);
void status_set(classWEAPON *, int);
unsigned int seq_get(classMOTION_SPLINE *, int);
unsigned int frame_no_get(classMOTION_SPLINE *, int);
void weapon_throw_dir_set(classEMNPC_CORE *, classEMNPC_CORE *, classWEAPON *, int);
void weapon_throw_spd_set(classEMNPC_CORE *, classEMNPC_CORE *, classWEAPON *, float *, float *);
void throw_param_set(classWEAPON *, int, int);
void motion_id_set(classWEAPON *, unsigned char);
}

void em31_special_weapon_supply(classEMNPC_CORE *pEm)
{
    EMPLOT_EMR_NODE_WORK *pNode;
    classWEAPON *pWep;
    float dist;
    short dir;

    switch (pEm->mRno3) {
    case 0:
        pEm->mRno3++;
        DAT_004b1f4c->m8 = 1;
        DAT_004b1f4c->mpNode = emr_near_node_get(&DAT_00556a10, pEm->mPos, 3);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->mot_set(2562, 64);
        if (DAT_004b1f4c->mpNode && DAT_004b1f4c->mpNode->mType == 2)
            pEm->mMuteki_flag = -1;
        break;
    case 1:
        if (Vu0_distance(pEm->mPos, DAT_004b1f4c->mpNode->mPos) < 150.0f) {
            if (DAT_004b1f4c->mpNode && DAT_004b1f4c->mpNode->mType == 2)
                pEm->mMuteki_flag = -1;
            if ((DAT_004b1f4c->mpNode = emr_next_node_get(&DAT_00556a10, DAT_004b1f4c->mpNode)) == 0) {
                pEm->mRno3++;
                com_wep_ex_motion_set(pEm, 1, 0);
                pEm->mpMotion->mot_set(2608, 64);
                return;
            }
        }
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], DAT_004b1f4c->mpNode->mPos[0],
                      DAT_004b1f4c->mpNode->mPos[2]);
        Dir_move(&pEm->mRot_y, dir, 128);
        break;
    case 2:
        pEm->mRno3++;
        if (!DAT_004b1f4c->mpTarget->mpWeapon[0] && !(DAT_004b1f4c->mpTarget->m30 & 0x1400000000UL)) {
            if (pEm->mId == 49) {
                pEm->mpWeapon[0] = weapon_equip(pEm, 209, 0, 0, 0, 0, -1);
                pEm->mpWeapon[2] = weapon_equip(pEm, 208, 0, 0, 2, 0, -1);
            }
            else {
                pEm->mpWeapon[0] = weapon_equip(pEm, 208, 0, 0, 0, 0, -1);
                pEm->mpWeapon[2] = weapon_equip(pEm, 209, 0, 0, 2, 0, -1);
            }
        }
        else {
            if (pEm->mId == 49)
                pEm->mpWeapon[0] = weapon_equip(pEm, 208, 0, 0, 0, 0, -1);
            else
                pEm->mpWeapon[0] = weapon_equip(pEm, 209, 0, 0, 0, 0, -1);
        }
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->mot_set(2562, 64);
        DAT_004b1f4c->mpNode = emr_near_node_get(&DAT_00556a10, pEm->mPos, 3);
        DAT_004b1f4c->mpNode = emr_prev_node_get(&DAT_00556a10, DAT_004b1f4c->mpNode, 3);
        break;
    case 3:
        if (Vu0_distance(pEm->mPos, DAT_004b1f4c->mpNode->mPos) < 100.0f) {
            if (pEm->mpWeapon[2]) {
                if (DAT_004b1f4c->mpNode->mType == 3) {
                    pEm->mRno3 = 10;
                    DAT_004b1f4c->mTimer = 300;
                    com_wep_ex_motion_set(pEm, 0, 0);
                    pEm->mpMotion->mot_set(2608, 64);
                    DAT_004b1f4c->mpTarget->m9ef = 1;
                    return;
                }
            }
            else {
                if (DAT_004b1f4c->mpNode->mType == 2) {
                    pEm->mRno3++;
                    pEm->mMuteki_flag = 0;
                    pEm->mAdj_off_flag &= ~3;
                    com_wep_ex_motion_set(pEm, 0, 0);
                    pEm->mpMotion->mot_set(2608, 64);
                    return;
                }
            }
            if ((DAT_004b1f4c->mpNode = emr_prev_node_get(&DAT_00556a10, DAT_004b1f4c->mpNode, 3)) == 0) {
                pEm->mRno3++;
                pEm->mMuteki_flag = 0;
                pEm->mAdj_off_flag &= ~3;
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->mot_set(2608, 64);
                return;
            }
        }
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], DAT_004b1f4c->mpNode->mPos[0],
                      DAT_004b1f4c->mpNode->mPos[2]);
        Dir_move(&pEm->mRot_y, dir, 128);
        break;
    case 4:
        DAT_004b1f4c->m8 = 0;
        pEm->mMuteki_flag = 0;
        pEm->mAdj_off_flag &= ~3;
        DAT_004b1f4c->m4e = 0;
        break;
    case 10:
        pNode = emr_node_get(&DAT_00556a10, 3, 2);
        dist = Vu0_distance(DAT_004b1f4c->mpTarget->mPos, pNode->mPos);
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pNode->mPos[0], pNode->mPos[2]);
        Dir_move(&pEm->mRot_y, dir, 128);
        if (dist < 100.0f) {
            pEm->mRno3++;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->mot_set(2613, 64);
        }
        else if (DAT_004b1f4c->mTimer) {
            DAT_004b1f4c->mTimer--;
        }
        else if (pEm->mpWeapon[0]) {
            pEm->mRno3 = 12;
            status_set(pEm->mpWeapon[0], 4);
            pEm->mpWeapon[0] = 0;
            com_wep_ex_motion_set(pEm, 4, 0);
            pEm->mpMotion->mot_set(0xfff0a27, 128);
        }
        break;
    case 11:
        pEm->mCondition |= 0x8000000;
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], DAT_004b1f4c->mpTarget->mPos[0],
                      DAT_004b1f4c->mpTarget->mPos[2]);
        Dir_move(&pEm->mRot_y, dir, 128);
        if (seq_get(pEm->mpMotion, 0) & 0x20000) {
            weapon_throw_dir_set(pEm, DAT_004b1f4c->mpTarget, pEm->mpWeapon[0], 0);
            weapon_throw_spd_set(pEm, DAT_004b1f4c->mpTarget, pEm->mpWeapon[0], &pEm->mThrow_spd,
                                 &pEm->mThrow_spd_y);
            throw_param_set(pEm->mpWeapon[0], 0, 0);
        }
        if (pEm->mpMotion->end_check(0)) {
            pEm->mRno3++;
            com_wep_ex_motion_set(pEm, 4, 0);
            pEm->mpMotion->mot_set(0xfff0a27, 128);
        }
        break;
    case 12:
        if (frame_no_get(pEm->mpMotion, 0) < 27 && (pWep = pEm->mpWeapon[2]) != 0) {
            pEm->mRno3++;
            motion_id_set(pWep, pWep->mId);
            com_wep_motion_set(pEm);
            pWep->m395 = 0;
        }
    case 13:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mRno3 = 3;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->mot_set(2562, 64);
            DAT_004b1f4c->mpNode = emr_near_node_get(&DAT_00556a10, pEm->mPos, 3);
            DAT_004b1f4c->mpNode = emr_prev_node_get(&DAT_00556a10, DAT_004b1f4c->mpNode, 3);
        }
        break;
    }

    if (pEm->mMuteki_flag)
        pEm->mAdj_off_flag |= 3;
    else
        pEm->mAdj_off_flag &= ~3;
}

#endif
