// Recovered from om10.cpp: om10_tree_wait at 0x2f1060, 452 bytes.
// om10 tree wait

// Recovered from om10.cpp: om10_tree_wait at 0x2f1060, 452 bytes.
// The om10 tree takes hits: each hit costs a life and plays the hit spark at
// the hit point.  Below half life it shows its damaged parts; at no life it
// raises its break event flag, shows the broken trunk, moves to state
// (1, 1, 2) and plays the fall sound and effect.

#ifndef RECOVERED_OM10_TREE_WAIT_CPP
#define RECOVERED_OM10_TREE_WAIT_CPP

#include "include/vu0.h"

class classEFFECT;

struct HIT_WORK {
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mHit_pos;         // +0x90
};

struct LOCKON_WORK {
    unsigned char mFlag;            // +0x0
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
};

class classLOCKON {
public:
    LOCKON_WORK *get_hit_work_adr(int id);
};

class classWORK_CORE;

class classMODEL {
public:
    unsigned char _pad_0[0xb0];

    void parts_disp_change(int no, int ctrl);
    void set_parts_disp(classWORK_CORE *pWork);
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char m4;               // +0x4
    unsigned char _pad_5[15];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_100[0x280];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0xac];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x9c];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x1e2];
    unsigned short mBreak_flag;     // +0x6b0

    int damage_check(unsigned int id, unsigned int flag);
};

extern unsigned int DAT_00552264[];

classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);
void se_call(unsigned int id, unsigned int obj, float *pos, unsigned int a3, signed char a4, unsigned char a5);

#define FLAG_SET(tbl, no) ((tbl)[(unsigned int)(no) >> 5] |= 1 << ((no) & 0x1f))

void om10_tree_wait(classOM *pOm)
{
    classMODEL *pMod = &pOm->mModel;
    float ratio;
    sceVu0FVECTOR pos;

    if (pOm->damage_check(0, 1)) {
        pOm->mLife--;
        pOm->mMuteki_flag = 10;
        sceVu0CopyVector(pos, pOm->mHit.get_hit_work_adr(0)->mHit_pos);
        ratio = 1.0f / pos[3];
        pos[0] *= ratio;
        pos[1] *= ratio;
        pos[2] *= ratio;
        pos[3] = 1.0f;
        Set_all_tbl_efc_pos(46, 0x800, pos);
        if (pOm->mLife <= 0) {
            if (pOm->mBreak_flag) {
                FLAG_SET(DAT_00552264, pOm->mBreak_flag);
            }
            pMod->parts_disp_change(1, 21);
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 2;
            pOm->mRno3 = 0;
            se_call(0x1100b00, (unsigned int)pOm, (float *)((char *)pOm + 0x90), 0, 0, 0);
            Set_all_tbl_efc_pos(42, 0x800, pos);
        } else {
            if (pOm->mLife <= pOm->mLife_max / 2) {
                pOm->m4 = 1;
                pMod->set_parts_disp((classWORK_CORE *)pOm);
            }
            se_call(0x100b00, (unsigned int)pOm, (float *)((char *)pOm + 0x90), 0, 0, 0);
        }
    }
}

#endif
