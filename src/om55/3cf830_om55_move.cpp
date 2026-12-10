// Recovered from om55.cpp: om55_move at 0x3cf830, 524 bytes.
// om55 move

// Recovered from om55.cpp: om55_move at 0x3cf830, 524 bytes.
// Runs object 55. In its first state it clears its event flag (88 past its
// event base), arms its hit sphere and starts falling once flag 78 is set;
// in the falling state it runs om55_fall. Whenever it is hit it sprays hit
// particles at the contact point and plays its hit sound, and when a
// character holding a weapon struck it, that weapon's impact sound too.

#ifndef RECOVERED_OM55_MOVE_CPP
#define RECOVERED_OM55_MOVE_CPP

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x8f];
    sceVu0FVECTOR mHit_pos;         // +0x90
};

class classHIT {
public:
    unsigned char _pad_0[1];
    HIT_WORK *get_hit_work_adr(int id);
};

class classWORK_CORE {
public:
    unsigned char _pad_0[1];
    unsigned char mKind;            // +0x1
    unsigned char mType;            // +0x2
    unsigned char _pad_3[0x8d];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x2e4];
    classWORK_CORE *mpWep;          // +0x384
};

struct OM55_FREE {
    unsigned char _pad_0[1];
};

class classOM {
public:
    unsigned char _pad_0[1];
    unsigned char mKind;            // +0x1
    unsigned char mType;            // +0x2
    unsigned char _pad_3[17];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mEvent;           // +0x18
    unsigned char _pad_19[0x77];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x390];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x43];
    classWORK_CORE *mpDmg_work;     // +0x474

    int damage_check(unsigned int id, unsigned int flag);
};

#define FLAG_CLR(tbl, no) ((tbl)[(unsigned int)(no) >> 5] &= ~(1 << ((no) & 0x1f)))
static inline unsigned int FLAG_CHK(unsigned int *tbl, unsigned int no) { unsigned int *p = &tbl[no >> 5]; return *p & (1 << (no & 0x1f)); }

extern unsigned int DAT_00552230[];

void om55_fall(classOM *pOm);
void Set_hit_particle(float *pos);
void se_call_setid_com(unsigned int id, unsigned int work, unsigned char kind, unsigned char type,
                       float *pos, unsigned int flag, signed char vol, unsigned char pan);

void om55_move(classOM *pOm)
{
    sceVu0FVECTOR pos;
    float ratio;

    switch (pOm->mRno2) {
    case 0:
        FLAG_CLR(DAT_00552230, pOm->mEvent + 88);
        pOm->mHit.get_hit_work_adr(0)->mFlag = 1;
        if (FLAG_CHK(DAT_00552230, pOm->mEvent + 78)) {
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 1;
            pOm->mRno3 = 0;
        }
        break;
    case 1:
        om55_fall(pOm);
        break;
    }
    if (pOm->damage_check(0, 1)) {
        sceVu0CopyVector(pos, pOm->mHit.get_hit_work_adr(0)->mHit_pos);
        ratio = 1.0f / pos[3];
        pos[0] *= ratio;
        pos[1] *= ratio;
        pos[2] *= ratio;
        pos[3] = 1.0f;
        Set_hit_particle(pos);
        se_call_setid_com(0x4550b00, (unsigned int)pOm, pOm->mKind, pOm->mType, pOm->mPos, 0, 0, 0);
        classWORK_CORE *pAtk = pOm->mpDmg_work;
        switch (pAtk->mKind) {
        case 4:
            if (pAtk->mpWep == 0) {
                break;
            }
            switch (pAtk->mpWep->mKind) {
            default:
            case 0:
                se_call_setid_com(0x16000600, (unsigned int)pAtk, pAtk->mKind, pAtk->mType, pAtk->mPos, 0, 0, 0);
                break;
            case 2:
                se_call_setid_com(0x34000600, (unsigned int)pAtk, pAtk->mKind, pAtk->mType, pAtk->mPos, 0, 0, 0);
                break;
            }
            break;
        }
    }
}

#endif
