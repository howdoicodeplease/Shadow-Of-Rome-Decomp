// Recovered from emf2.cpp: emf2_special_stun_powder at 0x37ff10, 408 bytes.
// stun powder throw

// Recovered from emf2.cpp: emf2_special_stun_powder at 0x37ff10, 408 bytes.
// State 0 starts the stun powder throw (motion 2631).  State 1 becomes
// invulnerable and turns toward the target when the motion asks for it,
// spawns the powder cloud object (12, 55) at the hand with its sound on the
// motion's spawn bit, and clears the attack state when it ends.

#ifndef RECOVERED_EMF2_SPECIAL_STUN_POWDER_CPP
#define RECOVERED_EMF2_SPECIAL_STUN_POWDER_CPP

#include "include/vu0.h"

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1a[1];
    unsigned char m10;
    char pad1[0xc - 11];
    unsigned char m12;
    unsigned char m13;
    char pad2[0x14 - 0xe];
    short m14;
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
    char pad5[0x4cd - 0x384];
    signed char mMuteki_flag;
    char pad6[0x73b - 0x4ce];
    unsigned char m73b;
};

class classWORK_MAN {
public:
    classEMNPC_CORE *malloc(unsigned int type, unsigned int id, unsigned int a3, unsigned int a4);
    void *get_pl_work_adr(int no, void *p);
};

extern GAME_STATE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void emf2_special_stun_powder(classEMNPC_CORE *pEm)
{
    classEMNPC_CORE *pCtrl;

    DAT_004e69e0.get_pl_work_adr(0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1ee8->m8 = 1;
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion->frame_set(2631, 64);
    case 1:
        if (seq_get(pEm->mpMotion, 0) & 0x400000)
            pEm->mMuteki_flag = 1;
        if (seq_get(pEm->mpMotion, 0) & 0x800000)
            Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        if (seq_get(pEm->mpMotion, 0) & 0x40000) {
            pCtrl = DAT_004e69e0.malloc(12, 55, 1, 0);
            if (pCtrl != 0) {
                pCtrl->m380 = pEm;
                sceVu0CopyVector(pCtrl->mPos, (float *)(pEm->me0 + 944));
                pCtrl->mB2 = pEm->mB2;
                se_call(0x2bc70600, (unsigned int)pCtrl, pCtrl->mPos, 0, 0, 0);
            }
        }
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1ee8->m8 = 0;
            DAT_004b1ee8->m10 = 0;
        }
        break;
    }
}

#endif
