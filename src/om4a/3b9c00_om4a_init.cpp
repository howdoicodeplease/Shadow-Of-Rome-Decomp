// Recovered from om4a.cpp: om4a_init at 0x3b9c00, 484 bytes.
// om4a_init; invariant hit_ofs fields set before loop, (float)i < 300/22.5

#ifndef RECOVERED_OM4A_INIT_CPP
#define RECOVERED_OM4A_INIT_CPP

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char mFlag;            // +0x00
    unsigned char _pad_1[0x68 - 1];
    unsigned short mType;           // +0x68
    unsigned char _pad_6a[2];
    unsigned short m6c;             // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[0x80 - 0x78];
    unsigned char mHit_flag;        // +0x80
    unsigned char _pad_81;
    unsigned short mDamage;         // +0x82
    unsigned char _pad_84[0xb0 - 0x84];
    unsigned long mAttr2;           // +0xb0
};

class classOBJ_MODEL;

class classHIT {
public:
    void init(classOBJ_MODEL *, int);
    void hit_work_set(int, int, int, float (*)[4][4], float (*)[4], float (*)[4], float, float, int, float);
    HIT_WORK * get_hit_work_adr(int);
};

class classMODEL {
public:
    unsigned char _pad_0[0x90];
    float (*mpMtx)[4][4];           // +0x90
    void parts_disp_change(int, int);
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel;              // +0x50
    unsigned char _pad_e4[0x270 - 0xe4];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x304 - 0x272];
    short mWeight;                  // +0x304
    unsigned char _pad_306[0x430 - 0x306];
    classHIT mHit;                  // +0x430
};

void om4a_init(classOM * pOm)
{
    sceVu0FVECTOR hit_ofs[2];
    classMODEL * pMod;
    unsigned int i;
    float gap;

    pMod = &pOm->mModel;
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pOm->mHit.init((classOBJ_MODEL *)pOm, 13);
    hit_ofs[0][3] = 1.0f;
    hit_ofs[1][3] = 1.0f;
    hit_ofs[0][1] = 45.0f;
    hit_ofs[1][1] = 45.0f;
    gap = 0.0f;
    for (i = 0; i < 300.0f / 22.5f; i++) {
        gap += 22.5f;
        hit_ofs[0][0] = -150.0f + gap;
        hit_ofs[1][0] = 150.0f - gap;
        hit_ofs[0][2] = -150.0f + gap;
        hit_ofs[1][2] = -150.0f + gap;
        pOm->mHit.hit_work_set(i, 4, (int)pOm, pMod->mpMtx, &hit_ofs[0], &hit_ofs[1], 45.0f, 45.0f, 13, 1.0f);
        pOm->mHit.get_hit_work_adr(i)->mAttr = 0x24014000008UL;
        pOm->mHit.get_hit_work_adr(i)->mType = 10000;
        pOm->mHit.get_hit_work_adr(i)->m6c = 100;
        pOm->mHit.get_hit_work_adr(i)->mHit_flag = 5;
    }
    pMod->parts_disp_change(0, 21);
    pOm->mWeight = 500;
}

#endif
