// Recovered from om49.cpp: om49_edge_wait at 0x3b92c0, 728 bytes.
// om49_edge_wait

#ifndef RECOVERED_OM49_EDGE_WAIT_CPP
#define RECOVERED_OM49_EDGE_WAIT_CPP

#include "include/vu0.h"

class classEFFECT;
class classHIT;
class classLOCKON;
class classLOCKON_MAN;

struct HIT_WORK {
    unsigned char mFlag;
    unsigned char _pad_1[0x8f];
    sceVu0FVECTOR mPos;             // +0x90
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;
    unsigned char _pad_40[0xc0 - 0x40];
    short mAng[4];                  // +0xc0
    unsigned char _pad_c8[0xe0 - 0xc8];
};

class classMODEL {
public:
    unsigned char _pad_0[0x62];
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x80 - 0x64];
    _JNT_WK *mpJnt;                 // +0x80
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char mFree0; // +0x18
    unsigned char mFree1; // +0x19
    unsigned char _pad_1a[0x30 - 0x1a];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[0x50 - 0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_mod[0x90 - 0x50 - sizeof(classMODEL)];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x270 - 0xa0];
    short mTimer0; // +0x270
    unsigned char _pad_272[0x382 - 0x272];
    short mLife; // +0x382
    unsigned char _pad_384[0x430 - 0x384];
    unsigned char mHit[0xc];        // +0x430
    unsigned char mLockon[0x10];    // +0x43c
    unsigned char _pad_44c[0x6b0 - 0x44c];
    unsigned short mBreak_flag; // +0x6b0
};

extern unsigned int DAT_00552264[];
extern classLOCKON_MAN DAT_004e7080;

extern "C" void Om_jnt_make_matrix(_JNT_WK *);
extern "C" int damage_check(classOM *, unsigned int, unsigned int);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void Set_hit_particle(float *);
extern "C" void parts_disp_change(classMODEL *, int, int);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" int lockon_entry(classLOCKON_MAN *, classLOCKON *, unsigned char);

#define FLAG_SET(tbl, no) ((tbl)[(unsigned int)(no) >> 5] |= 1 << ((no) & 0x1f))

void om49_edge_wait(classOM * pOm)
{
    sceVu0FVECTOR pos;
    classMODEL * pMod = &pOm->mModel;
    int damage;

    if (pOm->mFree0 & 1) {
        pMod->mDir_y -= pOm->mFree1;
        pMod->mpJnt[1].mAng[1] += pOm->mFree1;
    } else {
        pMod->mDir_y += pOm->mFree1;
        pMod->mpJnt[1].mAng[1] -= pOm->mFree1;
    }
    Om_jnt_make_matrix(&pMod->mpJnt[1]);
    damage = damage_check(pOm, 0, 1);
    if (damage) {
        pOm->mLife -= (short)damage;
        pOm->mTimer0 = 10;
        sceVu0CopyVector(pos, get_hit_work_adr((classHIT *)pOm->mHit, 0)->mPos);
        *(float *)0x700002e0 = 1.0f / pos[3];
        pos[0] *= *(float *)0x700002e0;
        pos[1] *= *(float *)0x700002e0;
        pos[2] *= *(float *)0x700002e0;
        pos[3] = 1.0f;
        Set_hit_particle(pos);
        if (pOm->mLife <= 0) {
            if (pOm->mBreak_flag) {
                FLAG_SET(DAT_00552264, pOm->mBreak_flag);
            }
            parts_disp_change(pMod, 1, 21);
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 2;
            pOm->mRno3 = 0;
            se_call(0x3490b00, pOm, pOm->mPos, 0, 0, 0);
            sceVu0CopyVector(pos, pOm->mPos);
            pos[1] += 140.0f;
            Set_all_tbl_efc_pos(38, 2048, pos);
            get_hit_work_adr((classHIT *)pOm->mHit, 0)->mFlag = 0;
            get_hit_work_adr((classHIT *)pOm->mHit, 1)->mFlag = 0;
            get_hit_work_adr((classHIT *)pOm->mHit, 2)->mFlag = 0;
            pOm->mCondition2 |= 0x2000000000UL;
        } else {
            se_call(0x4490b00, pOm, pOm->mPos, 0, 0, 0);
        }
    }
    if (pOm->mTimer0) {
        pOm->mTimer0--;
        get_hit_work_adr((classHIT *)pOm->mHit, 0)->mFlag = 0;
    } else {
        get_hit_work_adr((classHIT *)pOm->mHit, 0)->mFlag = 1;
    }
    lockon_entry(&DAT_004e7080, (classLOCKON *)pOm->mLockon, 0);
}

#endif
