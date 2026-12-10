// Recovered from em02.cpp: em02_damage_fake_attack at 0x257fd0, 576 bytes.
// small clean C

// em02_damage_fake_attack at 0x257fd0, 576 bytes. Recovered from em02.cpp.
// Fake-attack damage reaction: starts motion 2625 (setting up the weapon
// attack when the held weapon allows it), spawns the dust effect and sound
// on sequence bit 31, then once the motion ends quits the damage state and
// resumes the controller. Until then the attack parameters are updated
// each frame.

#ifndef RECOVERED_EM02_DAMAGE_FAKE_ATTACK_CPP
#define RECOVERED_EM02_DAMAGE_FAKE_ATTACK_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void motion_set(int, int);
    void frame_add_set(int, unsigned int);
};

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long m4e8;             // +0x4e8
};

class classMODEL {
public:
    char pad0[0x530];
    sceVu0FVECTOR m530;             // +0x530
};

class classEM_CONTROLLER {
public:
    void ctrl_resume(void);
};

class classCTRL {
public:
    char pad0[0x18];
    unsigned char m18;              // +0x18
    char pad19[0x90 - 0x19];
    sceVu0FVECTOR mPos;             // +0x90
    char padA0[0x380 - 0xa0];
    void *mpParent;                 // +0x380
};

class classWORK_MAN {
public:
    void *malloc(unsigned int, unsigned int, unsigned int, unsigned int);
};

class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long m20;              // +0x20
    char pad28[0x30 - 0x28];
    unsigned long m30;              // +0x30
    char pad38[0xb2 - 0x38];
    short mDir_y;                   // +0xb2
    char padB4[0xe0 - 0xb4];
    classMODEL *mpModel;            // +0xe0
    char padE4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMot;      // +0x21c
    char pad220[0x520 - 0x220];
    classWEAPON *mpWep;             // +0x520
    char pad524[0x71d - 0x524];
    unsigned char m71d;             // +0x71d
    char pad71e[0x739 - 0x71e];
    unsigned char m739;             // +0x739
    char pad73a;
    unsigned char m73b;             // +0x73b
    char pad73c[0xa00 - 0x73c];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
    void com_wep_motion_set(void);
    void com_attack_param_init(int, int);
    void com_attack_param_set(void);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    unsigned long em_sequence_ck(unsigned long);
    void damage_quit(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

extern classWORK_MAN DAT_004e69e0;

void RotVectorY(float *, float *, short);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void em02_damage_fake_attack(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpCtrl;
    classCTRL *pWork;
    sceVu0FVECTOR pos0;
    classWEAPON *pWep;

    switch (pEm->m739) {
    case 0:
        pEm->m20 |= 0x80000000UL;
        pEm->com_wep_motion_set();
        pEm->mpMot->motion_set(2625, 64);
        pEm->m71d &= 0xcf;
        pEm->m73b = 0;
        if ((pWep = pEm->mpWep) != 0) {
            if (pWep->m4e8 & 0x0010000000000000UL)
                pEm->com_attack_param_init(2, 16);
            else
                pEm->m73b = 1;
        }
        pEm->m739++;
    case 1:
        if (!pEm->mpWep || pEm->m73b) {
            if (pEm->em_sequence_ck(0xffffffff80000000UL) &&
                (pWork = (classCTRL *)DAT_004e69e0.malloc(12, 7, 2, 0)) != 0) {
                pWork->mpParent = pEm;
                pWork->m18 = 1;
                pos0[0] = 0.0f;
                pos0[2] = 50.0f;
                pos0[1] = 0.0f;
                pos0[3] = 0.0f;
                RotVectorY(pos0, pos0, pEm->mDir_y);
                sceVu0AddVector(pWork->mPos, pos0, pEm->mpModel->m530);
                se_call(0x0e000400, (unsigned int)pEm, pos0, 0, 0, 0);
            }
        }
        pEm->m30 |= 8;
    case 2:
        if (pEm->mpMot->end_check(0)) {
            pEm->com_wep_motion_set();
            pEm->mpMot->frame_add_set(0, 0);
            pEm->damage_quit(1);
            pCtrl->ctrl_resume();
            pEm->m739 = 3;
            return;
        }
        break;
    case 3:
        return;
    }
    if (pEm->mpWep && !pEm->m73b)
        pEm->com_attack_param_set();
}

#endif
