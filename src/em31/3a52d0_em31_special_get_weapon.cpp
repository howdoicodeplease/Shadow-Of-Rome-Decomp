// Recovered from em31.cpp: em31_special_get_weapon at 0x3a52d0, 460 bytes.
// em31 weapon pickup; gp 0x4b8a70 for the DAT_004b1f4c slot

// em31_special_get_weapon  0x3a52d0  (460 bytes)
// Em31 special action: looks for a weapon on the ground, turns and walks to
// it, and picks it up once within 300 units.

#ifndef RECOVERED_EM31_SPECIAL_GET_WEAPON_CPP
#define RECOVERED_EM31_SPECIAL_GET_WEAPON_CPP

#include "include/vu0.h"

// EMNPC free block cached by em31_last_func (gp-27428).
extern unsigned char *DAT_004b1f4c __attribute__((section(".sdata")));

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
};

class classEMNPC_CORE;

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x384 - 0xa0];
    classEMNPC_CORE *mpOwner;       // +0x384
    unsigned char _pad_388[0x395 - 0x388];
    unsigned char mHand;            // +0x395
    signed char m396;               // +0x396
    signed char mHold;              // +0x397
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long mAttr;            // +0x4e8

    void status_set(int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x73b - 0x220];
    unsigned char mAction_rno1;     // +0x73b

    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
};

classWEAPON *em31_search_weapon(classEMNPC_CORE *pEm);
short Dir_get(float, float, float, float);
void Dir_move(short *, short, short);
float Vu0_distance(float *, float *);

void em31_special_get_weapon(classEMNPC_CORE *pEm)
{
    classWEAPON *pWep;
    float dist;
    short dir;

    switch (pEm->mAction_rno1) {
    case 0:
        pEm->mAction_rno1++;
        DAT_004b1f4c[8] = 1;
        pEm->com_wep_ex_motion_set(0, 0);
        pEm->mpMotion->mot_set(0xa01, 64);
        break;
    case 1:
        pWep = em31_search_weapon(pEm);
        if (!pWep) {
            pEm->mAction_rno1++;
            break;
        }
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pWep->mPos[0], pWep->mPos[2]);
        Dir_move(&pEm->mDir_y, dir, 64);
        dist = Vu0_distance(pEm->mPos, pWep->mPos);
        if (!pWep->mHold && dist < 300.0f) {
            pEm->mAction_rno1++;
            pEm->com_wep_ex_motion_set(0, 0);
            pEm->mpMotion->mot_set(0xa36, 64);
            pWep->status_set(2);
            pWep->mpOwner = pEm;
            pWep->m396 = -1;
            switch (pWep->mAttr & 3) {
            case 1:
            case 3:
                pWep->mHand = 0;
                break;
            case 2:
                pWep->mHand = 1;
                break;
            }
        }
        break;
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            DAT_004b1f4c[8] = 0;
        }
        break;
    }
}

#endif
