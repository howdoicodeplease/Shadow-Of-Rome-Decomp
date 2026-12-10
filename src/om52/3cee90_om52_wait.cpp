// Recovered from om52.cpp: om52_wait at 0x3cee90, 432 bytes.

// Recovered from om52.cpp: om52_wait at 0x3cee90, 432 bytes.
// Object 52 clears its event flag (78 + free 0), registers its two collision
// boxes once, then waits for a hit check. On a hit it records the attacker,
// flags its target, and when the attacker's attack bits are set removes the
// collision boxes; it then moves to state (1, 1, 1). The joint matrix is updated every frame.

#ifndef RECOVERED_OM52_WAIT_CPP
#define RECOVERED_OM52_WAIT_CPP

#include "include/vu0.h"

class classWORK_CORE;
struct _JNT_WK;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

struct OM52_TARGET {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

struct OM52_ATTACKER {
    unsigned char _pad_0[0x448];
    unsigned long mAtk_attr;        // +0x448
};

struct OM52_FREE {
    unsigned char _pad_0[4];
    OM52_TARGET *pTarget;           // +0x4
    unsigned char _pad_8[4];
    OM52_ATTACKER *pAttacker;       // +0xc
    unsigned char mAdd_flag;        // +0x10
    unsigned char mAtk;             // +0x11
};

struct OM_JNT_HEAD {
    unsigned char _pad_0[0xe0];
    unsigned char mJnt[1];          // +0xe0
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x77];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x1c];
    OM_JNT_HEAD *mpJnt_head;        // +0xd0
    unsigned char _pad_d4[0x4cd];
    unsigned char mCheck_kind_no;   // +0x5a1
    unsigned char _pad_5a2[2];
    OM52_ATTACKER *mpCheck_obj;     // +0x5a4
    unsigned char _pad_5a8[0x1c4];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern unsigned int DAT_00552230[];

#define FLAG_CLR(tbl, no) ((tbl)[(unsigned int)(no) >> 5] &= ~(1 << ((no) & 0x1f)))

void Om_jnt_make_matrix(_JNT_WK *pJnt);

static inline void om52_adj_add(classOM *pOm)
{
    OM52_FREE *pOf = (OM52_FREE *)pOm->mOm_free;
    sceVu0FVECTOR rad0 = { -13.0f, 0.0f, -13.0f, 1.0f };
    sceVu0FVECTOR rad1 = { 13.0f, 50.0f, 13.0f, 1.0f };

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree, pOm->mPos,
                                    pOm->mDir_y, rad0, rad1, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree + 1, pOm->mPos,
                                    pOm->mDir_y, rad0, rad1, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

void om52_wait(classOM *pOm)
{
    OM52_FREE *pOf = (OM52_FREE *)pOm->mOm_free;
    _JNT_WK *pJnt = (_JNT_WK *)pOm->mpJnt_head->mJnt;

    FLAG_CLR(DAT_00552230, pOm->mFree0 + 78);
    om52_adj_add(pOm);
    if (pOm->mCheck_kind_no & 1) {
        pOf->pAttacker = pOm->mpCheck_obj;
        if (pOf->pTarget != 0) {
            pOf->pTarget->mFlag |= 2;
        }
        pOf->mAtk = pOf->pAttacker->mAtk_attr & 7;
        // The retail test widens the byte to 64 bits and back (dsll32/dsra32).
        if ((int)(unsigned long)pOf->mAtk) {
            OM52_FREE *pOf2 = (OM52_FREE *)pOm->mOm_free;

            if (pOf2->mAdd_flag != 0 && pOm->mpFree != 0) {
                DAT_004c8a60.remove_add_model(pOm->mpFree);
                DAT_004c8ad0.remove_add_model(pOm->mpFree + 1);
                pOf2->mAdd_flag = 0;
            }
        }
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 1;
        pOm->mRno3 = 0;
    }
    Om_jnt_make_matrix(pJnt);
}

#endif
