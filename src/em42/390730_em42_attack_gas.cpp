// Recovered from em42.cpp: em42_attack_gas at 0x390730, 320 bytes.

// em42_attack_gas at 0x390730, 320 bytes.

#ifndef RECOVERED_EM42_ATTACK_GAS_CPP
#define RECOVERED_EM42_ATTACK_GAS_CPP

#include "include/vu0.h"

class classPLAYER;
class classWORK_MAN;
class classMOTION_SPLINE;
class classOBJ_MODEL;
class classCHARACTER;

class classCTRL {
public:
    virtual void v8();
    virtual int vC(int);
    virtual void v10(unsigned int, unsigned int);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0xb2];
    short mB2;              // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    unsigned int m0e0;      // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classCTRL * m21c;       // +0x21c
    unsigned char _pad_220[0x71d - 0x220];
    unsigned char m71d;     // +0x71d
    unsigned char _pad_71e[0x73b - 0x71e];
    unsigned char m73b;     // +0x73b
};

extern unsigned char * DAT_004b1f0c __attribute__((section(".sdata")));
extern int DAT_004e69e0 __attribute__((section(".data")));

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" classOBJ_MODEL * malloc(classWORK_MAN *, unsigned int, unsigned int,
                                    unsigned int, unsigned int);

void em42_attack_gas(classEMNPC_CORE * pEm)
{
    classPLAYER * pPl;

    pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);

    switch (pEm->m73b) {
    case 0:
        pEm->m73b += 1;
        pEm->m71d = 0;
        DAT_004b1f0c[8] = 1;
        com_wep_ex_motion_set((classCHARACTER *)pEm, 0, 0);
        pEm->m21c->v10(0xa1c, 0x40);
        break;
    case 1: {
        unsigned int seq = seq_get((classMOTION_SPLINE *)pEm->m21c, 0);
        if ((seq & 0x40000) != 0) {
            classOBJ_MODEL * pObj =
                malloc((classWORK_MAN *)&DAT_004e69e0, 12, 53, 1, 0);
            if (pObj != 0) {
                *(unsigned int *)((char *)pObj + 0x380) = (unsigned int)pEm;
                sceVu0CopyVector((float *)((char *)pObj + 0x90),
                                 (const float *)(pEm->m0e0 + 1200));
                *(float *)((char *)pObj + 0x94) -= 100.0f;
                *(short *)((char *)pObj + 0xb2) = pEm->mB2;
            }
        }

        if (pEm->m21c->vC(0) != 0) {
            DAT_004b1f0c[8] = 0;
        }
        break;
    }
    }
}

#endif
