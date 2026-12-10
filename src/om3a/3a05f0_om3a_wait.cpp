// Recovered from om3a.cpp: om3a_wait at 0x3a05f0, 992 bytes.

#ifndef RECOVERED_OM3A_WAIT_CPP
#define RECOVERED_OM3A_WAIT_CPP

// Recovered from om3a.cpp: om3a_wait at 0x3a05f0, 992 bytes.
// Object 3a waits to be hit. Each hit sets the invincibility timer and
// raises effect 46 at the hit point. A hit that uses up its life breaks it:
// it sets its break flag, plays the break sound and spreads effect 43 along
// the line between the table's two points on its joint. A smaller hit takes
// the damage, plays the hit sound for strong attacks, and switches to the
// damaged model once half the life is gone.

#include "include/vu0.h"

class classEFFECT;
class classHIT;
class classWORK_CORE;

struct HIT_WORK {
    unsigned char mFlag;
    unsigned char _pad_1[0x8f];
    sceVu0FVECTOR mPos;             // +0x90
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;
    unsigned char _pad_40[0x0];
};

struct OM3A_DATA {
    unsigned char _pad_0[3];
    unsigned char mJnt;             // +0x3
    unsigned char _pad_4[1];
    unsigned char mNum;             // +0x5
    unsigned char _pad_6[0x1a];
    sceVu0FVECTOR mPos0;            // +0x20
    sceVu0FVECTOR mPos1;            // +0x30
};

struct OM3A_FREE {
    unsigned char _pad_0[4];
    OM3A_DATA *mpData;              // +0x4
};

class classMODEL {
public:
    unsigned char _pad_0[0x10];
};

class classOM {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[1];
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[15];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_60[0x30];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x40];
    _JNT_WK *mpJnt;                 // +0xe0
    unsigned char _pad_e4[0x1a8];
    unsigned int mAttr;             // +0x28c
    unsigned char _pad_290[0xf0];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0xac];
    unsigned char mHit[0xc];        // +0x430
    unsigned char _pad_43c[0x1c];
    unsigned long mDamage_attr;     // +0x458
    unsigned char _pad_460[0x6d];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x1e2];
    unsigned short mBreak_flag;     // +0x6b0
    unsigned char _pad_6b2[0xce];
    unsigned char mOm_free[0x20];   // +0x780

    int damage_check(unsigned int type, unsigned int flag);
};

extern unsigned int DAT_00552264[];

extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void set_parts_disp(classMODEL *, classWORK_CORE *);

#define FLAG_SET(tbl, no) ((tbl)[(unsigned int)(no) >> 5] |= 1 << ((no) & 0x1f))

void om3a_wait(classOM * pOm)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR ofs;
    unsigned long attr;
    OM3A_FREE * pOf = (OM3A_FREE *)pOm->mOm_free;
    classMODEL * pMod = &pOm->mModel;
    int damage;
    int i;
    float ratio;
    unsigned char vib_size;

    switch (pOm->mRno3) {
    case 0:
        damage = pOm->damage_check(0, 1);
        attr = pOm->mDamage_attr;
        if (damage) {
            pOm->mMuteki_flag = 10;
            sceVu0CopyVector(pos, get_hit_work_adr((classHIT *)pOm->mHit, 0)->mPos);
            *(float *)0x700002e0 = 1.0f / pos[3];
            pos[0] *= *(float *)0x700002e0;
            pos[1] *= *(float *)0x700002e0;
            pos[2] *= *(float *)0x700002e0;
            pos[3] = 1.0f;
            Set_all_tbl_efc_pos(46, 2048, pos);
            if (pOm->mLife <= damage) {
                if (pOm->mBreak_flag) {
                    FLAG_SET(DAT_00552264, pOm->mBreak_flag);
                }
                pOm->mRno0 = 1;
                pOm->mRno1 = 1;
                pOm->mRno2 = 2;
                pOm->mRno3 = 0;
                se_call_setid_com(0x13a0b00, (unsigned int)pOm, pOm->mGroup, pOm->mId, pOm->mPos, 0, 0, 0);
                i = pOf->mpData->mNum;
                Vu0SubVector(ofs, pOf->mpData->mPos1, pOf->mpData->mPos0);
                ofs[3] = 0.0f;
                sceVu0ApplyMatrix(ofs, pOm->mpJnt[pOf->mpData->mJnt].mMat, ofs);
                sceVu0ApplyMatrix(pos, pOm->mpJnt[pOf->mpData->mJnt].mMat, pOf->mpData->mPos0);
                if (i == 1) {
                    sceVu0ScaleVector(ofs, ofs, 0.5f);
                    Vu0AddVector(pos, pos, ofs);
                }
                if (i == 2) {
                    sceVu0ScaleVector(ofs, ofs, 1.0f);
                } else {
                    sceVu0ScaleVector(ofs, ofs, 1.0f / Vu0IntToFloat(i - 1));
                }
                while (i--) {
                    Set_all_tbl_efc_pos(43, 2048, pos);
                    Vu0AddVector(pos, ofs, pos);
                }
                pOm->mAttr |= 1;
                break;
            }
            pOm->mLife -= (short)damage;
            if (attr & 0x1ff) {
                se_call_setid_com(0x3a0b00, (unsigned int)pOm, pOm->mGroup, pOm->mId, pOm->mPos, 0, 0, 0);
                sceVu0CopyVector(pos, get_hit_work_adr((classHIT *)pOm->mHit, 0)->mPos);
                ratio = 1.0f / pos[3];
                pos[0] *= ratio;
                pos[1] *= ratio;
                pos[2] *= ratio;
                pos[3] = 1.0f;
                Set_all_tbl_efc_pos(46, 2048, pos);
            }
            if ((pOm->mLife_max >> 1) >= pOm->mLife) {
                pOm->mKind = 1;
                set_parts_disp(pMod, (classWORK_CORE *)pOm);
            }
        }
        break;
    case 1:
        break;
    }
}

#endif
