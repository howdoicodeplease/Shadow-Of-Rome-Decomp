// Recovered from om06.cpp: om06_gate_wait at 0x1fa6d0, 508 bytes.

#ifndef RECOVERED_OM06_GATE_WAIT_CPP
#define RECOVERED_OM06_GATE_WAIT_CPP

// Recovered from om06.cpp: om06_gate_wait at 0x1fa6d0, 508 bytes.
// Breakable gate, waiting state. A hit spawns a spark effect at the hit point
// and makes the gate briefly invulnerable. The damage counter grows by 257
// per hit; past 256 the gate loses a stage: on the last stage it breaks
// (moves to the broken state, plays the break sound and effect), otherwise
// it swaps its parts display and plays the crack sound. A player attacker
// feels a vibration, stronger when a stage was lost.

#include "include/vu0.h"

class classMODEL {
public:
    unsigned char _pad_0[0x40];
};

class classHIT {
public:
    unsigned char _pad_0[0x10];
};

struct HIT_WORK {
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

struct OM06_FREE {
    unsigned char _pad_0[4];
    short mDamage;                  // +0x4
};

struct VIB_WORK;
class classEFFECT;
class classWORK_CORE;

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[15];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char _pad_19[0x37];
    classMODEL mModel;              // +0x50
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x390];
    classHIT mHit;                  // +0x430
    unsigned char _pad_440[0x38];
    void *mpDamage_parent;          // +0x478
    unsigned char _pad_47c[0x51];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x2b2];
    OM06_FREE mOm_free;             // +0x780
};

extern void *DAT_004e6e60;
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));
extern "C" int damage_check(classOM *, unsigned int, unsigned int);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void parts_disp_change(classMODEL *, int, int);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" void set_parts_disp(classMODEL *, classOM *);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, signed char);

static inline void om06_parts_set(classOM *pOm, unsigned char stage)
{
    classMODEL *pModel = &pOm->mModel;

    if (stage >= 3) {
        parts_disp_change(pModel, 1, 21);
    } else {
        pOm->mKind = stage;
        set_parts_disp(pModel, pOm);
    }
}

void om06_gate_wait(classOM * pOm)
{
    OM06_FREE * pOf;
    int damage;
    unsigned char vib_size;
    sceVu0FVECTOR pos;
    float ratio;

    pOf = &pOm->mOm_free;
    switch (pOm->mRno3) {
    case 0:
        damage = damage_check(pOm, 0, 3);
        if (damage) {
            sceVu0CopyVector(pos, get_hit_work_adr(&pOm->mHit, 0)->mPos);
            ratio = 1.0f / pos[3];
            pos[0] *= ratio;
            pos[1] *= ratio;
            pos[2] *= ratio;
            pos[3] = 1.0f;
            Set_all_tbl_efc_pos(46, 2048, pos);
            pOm->mMuteki_flag = 20;
            pOf->mDamage += 257;
            if (pOf->mDamage > 256) {
                pOm->mFree0++;
                if (pOm->mFree0 > 0) {
                    pOm->mFree0 = 0;
                    parts_disp_change(&pOm->mModel, 1, 21);
                    pOm->mRno0 = 1;
                    pOm->mRno1 = 1;
                    pOm->mRno2 = 2;
                    pOm->mRno3 = 0;
                    se_call(0x40b00, pOm, pOm->mPos, 0, 0, 0);
                    Set_all_tbl_efc_pos(43, 2048, pos);
                } else {
                    om06_parts_set(pOm, pOm->mFree0);
                    se_call(0x3040b00, pOm, pOm->mPos, 0, 0, 0);
                }
                pOf->mDamage = 0;
                vib_size = 6;
            } else {
                vib_size = 2;
            }
            if (pOm->mpDamage_parent == DAT_004e6e60)
                set_common_vib(&DAT_004b1ba4, 0, 5, vib_size);
        }
        break;
    case 1:
        break;
    }
}

#endif
