// Recovered from om5f.cpp: om5f_wait at 0x3e6840, 512 bytes.
// om5f_wait

#ifndef RECOVERED_OM5F_WAIT_CPP
#define RECOVERED_OM5F_WAIT_CPP

// Recovered from om5f.cpp: om5f_wait at 0x3e6840, 512 bytes. Object 5f
// waiting to be broken. When it takes damage it sets the break effect at
// the hit point, turns its hit off, sets its timer, takes its collision
// models out of both scenery managers (when they were added), switches to
// the broken collision, goes to the broken state and plays its three break
// sounds.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classEFFECT;
class classHIT;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

struct HIT_WORK {
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;            // +0x90
};

struct OM5F_FREE {
    unsigned char _pad_0[0xc];
    int mTimer;                    // +0x0c
    int mAdd_flag;                 // +0x10
    unsigned char mNum0;           // +0x14
    unsigned char mNum1;           // +0x15
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x430 - 0xa0];
    unsigned char mHit[0x76c - 0x430]; // +0x430
    ADJ_SCR_PRIM_HANDLE * mpFree;  // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    unsigned char mFree[0x80];     // +0x780
};

extern int DAT_004c8ad0;
extern int DAT_004c8a60;

extern "C" int damage_check(classOM *, unsigned int, unsigned int);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void remove_add_model(classADJ_SCR_MAN *, ADJ_SCR_PRIM_HANDLE *);
extern "C" void om5f_set_scr(classOM *, unsigned char);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);

// Divides a vector by its w.
inline void vec_w_div(float * v)
{
    float ratio = 1.0f / v[3];

    v[0] *= ratio;
    v[1] *= ratio;
    v[2] *= ratio;
    v[3] = 1.0f;
}

inline void om5f_remove_scr(classOM * pOm)
{
    OM5F_FREE * pOf = (OM5F_FREE *)pOm->mFree;
    int i;

    if (pOf->mAdd_flag && pOm->mpFree) {
        for (i = 0; i < pOf->mNum0; i++) {
            remove_add_model((classADJ_SCR_MAN *)&DAT_004c8ad0, &pOm->mpFree[i]);
        }
        for (i = 0; i < pOf->mNum1; i++) {
            remove_add_model((classADJ_SCR_MAN *)&DAT_004c8a60, &pOm->mpFree[i] + pOf->mNum0);
        }
        pOf->mAdd_flag = 0;
    }
}

void om5f_wait(classOM * pOm)
{
    sceVu0FVECTOR pos;
    OM5F_FREE * pOf = (OM5F_FREE *)pOm->mFree;

    if (damage_check(pOm, 0, 1)) {
        sceVu0CopyVector(pos, get_hit_work_adr((classHIT *)pOm->mHit, 0)->mPos);
        vec_w_div(pos);
        Set_all_tbl_efc_pos(46, 0x100800, pos);
        get_hit_work_adr((classHIT *)pOm->mHit, 0)->mFlag = 0;
        pOf->mTimer = 25344;
        om5f_remove_scr(pOm);
        om5f_set_scr(pOm, 1);
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 1;
        pOm->mRno3 = 0;
        se_call(0x15f0b00, pOm, pOm->mPos, 0, 0, 0);
        se_call(0x25f0b00, pOm, pOm->mPos, 0, 0, 0);
        se_call(0x55f0b00, pOm, pos, 0, 0, 0);
    }
}

#endif
