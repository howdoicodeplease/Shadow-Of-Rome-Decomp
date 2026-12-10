// Recovered from em31.cpp: em31_attack_poison_blow at 0x3a8e50, 336 bytes.
// poison blow attack and cloud spawn

// Recovered from em31.cpp: em31_attack_poison_blow at 0x3a8e50, 336 bytes.
// State 0 starts the poison blow (motion 2632) and holds the shared attack
// state for 600 frames.  State 1 turns toward the target while the motion
// asks for it, spawns the poison cloud object (12, 50) at the hand when the
// motion's spawn bit is set, and clears the attack state when it ends.

#ifndef RECOVERED_EM31_ATTACK_POISON_BLOW_CPP
#define RECOVERED_EM31_ATTACK_POISON_BLOW_CPP

#include "include/vu0.h"

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xc - 9];
    unsigned char m12;
    unsigned char m13;
    char pad2[0x14 - 0xe];
    short m14;
    char pad3[0x46 - 0x16];
    short m46;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};

class classEMNPC_CORE {
public:
    char pad0[0x90];
    sceVu0FVECTOR mPos;
    char pad1[0xb2 - 0xa0];
    short mB2;
    char pad2[0xe0 - 0xb4];
    char *me0;
    char pad3[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x380 - 0x220];
    classEMNPC_CORE *m380;
    char pad5[0x73b - 0x384];
    unsigned char m73b;
};

class classWORK_MAN {
public:
    classEMNPC_CORE *malloc(unsigned int type, unsigned int id, unsigned int a3, unsigned int a4);
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);

void em31_attack_poison_blow(classEMNPC_CORE *pEm)
{
    classEMNPC_CORE *pCtrl;

    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f4c->m8 = 1;
        DAT_004b1f4c->m46 = 600;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_set(2632, 64);
        break;
    case 1:
        if (seq_get(pEm->mpMotion, 0) & 0x800000)
            Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
        if (seq_get(pEm->mpMotion, 0) & 0x40000) {
            pCtrl = DAT_004e69e0.malloc(12, 50, 1, 0);
            if (pCtrl != 0) {
                pCtrl->m380 = pEm;
                sceVu0CopyVector(pCtrl->mPos, (float *)(pEm->me0 + 688));
                pCtrl->mB2 = pEm->mB2;
            }
        }
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1f4c->m8 = 0;
            DAT_004b1f4c->m13 = 0;
            DAT_004b1f4c->m12 = 0;
        }
        break;
    }
}

#endif
