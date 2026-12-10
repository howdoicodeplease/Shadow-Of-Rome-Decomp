// Recovered from wep_opt.cpp: Wp0e_init_prog at 0x2715a0, 288 bytes.
// same shape as Wp12_init_prog

#ifndef RECOVERED_WP0E_INIT_PROG_CPP
#define RECOVERED_WP0E_INIT_PROG_CPP

#include "include/vu0.h"

class classWORK_CORE;
struct ADJ_OBJ_WORK;

class classADJ_OBJ {
public:
    ADJ_OBJ_WORK * init(classWORK_CORE * pParent, int work_num, unsigned int attr);
    ADJ_OBJ_WORK * work_set(sceVu0FVECTOR * pSize, sceVu0FMATRIX * pMat, sceVu0FVECTOR * pOffset);
};

struct WEP_JOINT {
    unsigned char _pad_0[0xd6];
    unsigned short mAttr; // +0xd6
    unsigned char _pad_d8[8];
};

struct WP0E_FREE {
    float vec[8][4]; // +0x0
    unsigned char flag[8]; // +0x80
};

class classWEAPON {
public:
    unsigned char _pad_0[80];
    unsigned int mAttr; // +0x50
    unsigned char _pad_54[60];
    sceVu0FVECTOR mPos; // +0x90
    unsigned char _pad_a0[26];
    unsigned short mJoint_num; // +0xba
    unsigned char _pad_bc[20];
    WEP_JOINT * mpJoint; // +0xd0
    unsigned char _pad_d4[12];
    sceVu0FMATRIX * mpWmat; // +0xe0
    unsigned char _pad_e4[412];
    classADJ_OBJ mAdj; // +0x280
    unsigned char _pad_281[687];
    WP0E_FREE * mpFree; // +0x530
};

void Wp0e_init_prog(classWEAPON * pWep)
{
    WP0E_FREE * pWf;
    sceVu0FMATRIX * pWmat;
    int count0;
    int count1;

    pWf = pWep->mpFree;
    for (count0 = 0; count0 < pWep->mJoint_num; count0++) {
        for (count1 = 0; count1 < 4; count1++) {
            pWf->vec[count0][count1] = 0.0f;
        }
        pWmat = &pWep->mpWmat[count0];
        Vu0CopyVector((*pWmat)[3], pWep->mPos);
        pWf->flag[count0] = 0;
    }
    pWep->mAttr |= 0x40;
    for (count0 = 2; count0 < pWep->mJoint_num; count0++) {
        pWep->mpJoint[count0].mAttr |= 0x40;
    }
    {
    sceVu0FVECTOR size = { 1.0f, 1.0f, 0.0f, 0.0f };
    pWep->mAdj.init((classWORK_CORE *)pWep, 1, 0x1010);
    pWep->mAdj.work_set(&size, &pWep->mpWmat[5], 0);
    }
}

#endif
