// Recovered from em03.cpp: em03_damage_sand_attack at 0x34c0e0, 464 bytes.
// big10 clean C

// Recovered from em03.cpp: em03_damage_sand_attack at 0x34c0e0, 464 bytes.
// em03 throws sand: plays the throw motion, and at frame 22 creates the
// sand effect work 50 units in front of it at its hand, with its sound;
// when the motion ends the damage state ends and control resumes.

#ifndef RECOVERED_EM03_DAMAGE_SAND_ATTACK_CPP
#define RECOVERED_EM03_DAMAGE_SAND_ATTACK_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classEM_CONTROLLER;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
class classEMNPC_EX;
class classOBJ_MODEL {
public:
    char pad0[0x18];
    unsigned char m18;              // +0x18
    char pad1[0x90 - 0x19];
    sceVu0FVECTOR mPos;             // +0x90
    char pad2[0x380 - 0xa0];
    classEMNPC_EX *mpParent;        // +0x380
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad0a[0x30 - 0x28];
    unsigned long mCondition2;      // +0x30
    char pad0b[0xb2 - 0x38];
    short mDir_y;                   // +0xb2
    char pad0c[0xe0 - 0xb4];
    char *mpJoint;                  // +0xe0
    char pad1[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x71d - 0x220];
    unsigned char mAttack_hit_flag; // +0x71d
    char pad3[0x739 - 0x71e];
    unsigned char mEmnpc_rno1;      // +0x739
    char pad4[0xa00 - 0x73a];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
};

extern classWORK_MAN DAT_004e69e0;

extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" classOBJ_MODEL *malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void RotVectorY(float *, float *, short);
extern "C" void sceVu0AddVector(float *, float *, float *);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void damage_quit(classEMNPC_EX *, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *);
extern "C" void com_attack_param_set(classEMNPC_EX *);

void em03_damage_sand_attack(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpCtrl;
    classOBJ_MODEL *pSand;
    sceVu0FVECTOR vec;

    switch (pEm->mEmnpc_rno1) {
    case 0:
        pEm->mCondition |= 0x80000000;
        com_attack_param_init(pEm, 0, 6);
        com_wep_ex_motion_set(pEm, 4, 96);
        pEm->mpMotion->set(2624, 64);
        pEm->mAttack_hit_flag &= 0xcf;
        pEm->mEmnpc_rno1 = 1;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 21) {
            if ((pSand = malloc(&DAT_004e69e0, 12, 7, 2, 0)) != 0) {
                pSand->mpParent = pEm;
                pSand->m18 = 1;
                vec[0] = 0.0f;
                vec[2] = 50.0f;
                vec[1] = 0.0f;
                vec[3] = 0.0f;
                RotVectorY(vec, vec, pEm->mDir_y);
                sceVu0AddVector(pSand->mPos, vec, (float *)(pEm->mpJoint + 1328));
                se_call(0xe000400, pEm, vec, 0, 0, 0);
            }
            pEm->mEmnpc_rno1 = 2;
        }
        pEm->mCondition2 |= 8;
    case 2:
        if (pEm->mpMotion->v1(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            damage_quit(pEm, 1);
            ctrl_resume(pCtrl);
            pEm->mEmnpc_rno1++;
        }
        break;
    }
    com_attack_param_set(pEm);
}

#endif
