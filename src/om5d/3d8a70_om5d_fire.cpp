// Recovered from om5d.cpp: om5d_fire at 0x3d8a70, 880 bytes.
// small clean C

// om5d_fire at 0x3d8a70, 880 bytes.

#ifndef RECOVERED_OM5D_FIRE_CPP
#define RECOVERED_OM5D_FIRE_CPP

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char mFlag; // +0x0
    unsigned char _pad_1[0xaf];
    unsigned long mAttr_ex; // +0xb0
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
};

class classOBJ_MODEL;
class classEFFECT;

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    float mPos[4]; // +0x40
};

struct OM5D_FREE {
    unsigned char _pad_0[4];
    float (*mpPos)[4]; // +0x4
    unsigned char _pad_8[4];
    unsigned short mHit_time; // +0xc
    unsigned char mNum; // +0xe
    unsigned char _pad_f;
    unsigned char mEfc_timer; // +0x10
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char mFree0; // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel; // +0x50
    unsigned char _pad_a0[0x1d0];
    short mTimer0; // +0x270
    unsigned char _pad_272[0x122];
    float m394; // +0x394
    unsigned char _pad_398[0x98];
    classHIT mHit; // +0x430
    unsigned char _pad_431[0x34f];
    OM5D_FREE mFree; // +0x780
};

extern unsigned int DAT_00552230[];
extern classEFFECT *Set_all_tbl_efc_obj(unsigned short, classOBJ_MODEL *, float *, unsigned char, unsigned char, unsigned int);

#define FLAG_OFF(no) (DAT_00552230[(unsigned int)(no) >> 5] &= ~(1 << ((no) & 31)))

static inline void om5d_fire_efc(classOM *pOm)
{
    OM5D_FREE *pOf = &pOm->mFree;
    int i;

    if (--pOf->mEfc_timer == 0) {
        pOf->mEfc_timer = 30;
        for (i = 0; i < pOf->mNum; i++)
            Set_all_tbl_efc_obj(18, (classOBJ_MODEL *)pOm, pOf->mpPos[i << 1], 0, 9, 0x400);
    }
}

static inline void om5d_hit_flag_set(classOM *pOm, int flag)
{
    OM5D_FREE *pOf = &pOm->mFree;
    int i;

    for (i = 0; i < pOf->mNum; i++)
        pOm->mHit.get_hit_work_adr(i)->mFlag = flag;
}

void om5d_fire(classOM *pOm)
{
    unsigned long attr_ex;
    OM5D_FREE *pOf;
    classMODEL *pMod;
    unsigned int i;
    int j;
    unsigned int no;
    unsigned int *p;

    pOf = &pOm->mFree;
    pMod = &pOm->mModel;
    switch (pOm->mRno3) {
    case 0:
        pMod->mPos[1] = pOm->m394;
        pOm->mTimer0 = 20;
        pOf->mEfc_timer = 1;
        pOm->mRno3++;
    case 1:
        om5d_fire_efc(pOm);
        if (--pOm->mTimer0 == 0) {
            om5d_hit_flag_set(pOm, 1);
            no = pOm->mFree0 + 154;
            p = &DAT_00552230[no >> 5];
            attr_ex = (*p & (1 << (no & 31))) ? (0x200UL << 32) : 0;
            for (i = 0; i < pOf->mNum; i++)
                pOm->mHit.get_hit_work_adr(i)->mAttr_ex = attr_ex;
            pOm->mTimer0 = pOf->mHit_time;
            pOm->mRno3++;
        }
        break;
    case 2:
        om5d_fire_efc(pOm);
        if (--pOm->mTimer0 == 0) {
            pOm->mTimer0 = 20;
            pOm->mRno3++;
        }
        break;
    case 3:
        pMod->mPos[1] -= 12.0f;
        if (--pOm->mTimer0 == 0) {
            for (j = 0; j < pOf->mNum; j++)
                pOm->mHit.get_hit_work_adr(j)->mFlag = 0;
            FLAG_OFF(pOm->mFree0 + 102);
            FLAG_OFF(pOm->mFree0 + 154);
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        }
        break;
    }
}

#endif
