// Recovered from wep_opt.cpp: Wp05_init_prog at 0x274ba0, 476 bytes.
// Wp05 init prog

// Recovered from wep_opt.cpp: Wp05_init_prog at 0x274ba0, 476 bytes.
// Weapon 05 setup (same start as Wp0e_init_prog): clears each joint's free
// work, puts every joint at the weapon's position, marks joints 2 and up,
// registers a push-out box on joint 11 and spawns its companion controller 4.
// Type 216 also lights a torch fire on joint 11 and arms hit work 1.

#ifndef RECOVERED_WP05_INIT_PROG_CPP
#define RECOVERED_WP05_INIT_PROG_CPP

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

class classOBJ_MODEL;

struct WP05_FREE {
    float vec[14][4]; // +0x0
    unsigned char flag[28]; // +0xe0
    classOBJ_MODEL * mpCtrl; // +0xfc
};

struct HIT_WORK {
    unsigned char _pad_0[0x60];
    void * mpOwner; // +0x60
    unsigned char _pad_64[0xc];
    unsigned long mAttr; // +0x70
    unsigned char _pad_78[8];
    unsigned char mHit_type; // +0x80
};

class classHIT {
public:
    unsigned char _pad_0[1];
    HIT_WORK * get_hit_work_adr(int id);
};

class classWORK_MAN {
public:
    classOBJ_MODEL * malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mType; // +0x2
    unsigned char _pad_3[0x18];
    unsigned char mFlag1b; // +0x1b
    unsigned char _pad_1c[0x34];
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
    unsigned char _pad_281[0x22f];
    classHIT mHit; // +0x4b0
    unsigned char _pad_4b1[0x7f];
    WP05_FREE * mpFree; // +0x530
};

extern classWORK_MAN DAT_004e69e0;
extern float DAT_00459460[];

unsigned int Set_torch_fire(float * ofs, classWEAPON * pPtr, unsigned char mat_no, unsigned char wait,
                            unsigned char seq, short z_ofs, unsigned short radius, unsigned char seq2,
                            float y_ofs);

void Wp05_init_prog(classWEAPON * pWep)
{
    WP05_FREE * pWf;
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
    pWep->mAdj.work_set(&size, &pWep->mpWmat[11], 0);
    }
    pWf->mpCtrl = DAT_004e69e0.malloc(12, 4, 2, 0);
    if (pWep->mType == 216) {
        Set_torch_fire(DAT_00459460, pWep, 11, 1, 8, -15, 4096, 13, -12.0f);
        pWep->mHit.get_hit_work_adr(1)->mpOwner = pWep;
        pWep->mHit.get_hit_work_adr(1)->mHit_type = 0;
        pWep->mHit.get_hit_work_adr(1)->mAttr = ((unsigned long)768 << 32) | 0x80000;
        pWep->mFlag1b = 0;
    } else {
        pWep->mFlag1b = 1;
    }
}

#endif
