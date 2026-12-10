// Recovered from om03.cpp: om03_wait at 0x1d99e0, 864 bytes.
// om03 wait and break

// Recovered from om03.cpp: om03_wait at 0x1d99e0, 864 bytes.
// The om03 object waits to be hit. On a hit it plays the hit spark at the
// hit point and takes the damage. When that empties its life it breaks:
// it shows the broken parts, raises the broken flag, and when the player
// broke it with weapon kind 4/9 the crowd cheers (with a bonus flag if the
// weapon is held by kind 8/2). Otherwise it swaps to the half or quarter
// damaged parts once its life falls to three quarters and to half. It plays the matching sound and, when
// the player did it, a pad rumble. It always stays registered for lock-on.

#ifndef RECOVERED_OM03_WAIT_CPP
#define RECOVERED_OM03_WAIT_CPP

#include "include/vu0.h"

class classEFFECT;
class classWORK_CORE;
struct VIB_WORK;

struct HIT_WORK {
    unsigned char _pad_0[0x78];
    unsigned long mResult;          // +0x78
    unsigned char _pad_80[0x10];
    sceVu0FVECTOR mHit_pos;         // +0x90
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
};

class classLOCKON {
public:
    unsigned char _pad_0[1];
};

class classLOCKON_MAN {
public:
    int lockon_entry(classLOCKON *pLockon, unsigned char flag);
};

class classMODEL {
public:
    unsigned char _pad_0[1];
    void parts_disp_change(int a, int b);
};

class classAUDIENCE {
public:
    int cheer_cnt_add(int a, int b, int c, unsigned char d);
};

struct WEP_OWNER {
    unsigned char _pad_0;
    unsigned char mType;            // +0x1
    unsigned char mKind;            // +0x2
};

struct DAMAGE_PARENT {
    unsigned char _pad_0;
    unsigned char mType;            // +0x1
    unsigned char mKind;            // +0x2
    unsigned char _pad_3[0x388 - 3];
    WEP_OWNER *mpOwner;             // +0x388
};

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
    unsigned char _pad_19[23];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x18];
    classMODEL mModel;              // +0x50
    unsigned char _pad_51[0x3f];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x380 - 0xa0];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x430 - 0x384];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xb];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x478 - 0x43d];
    DAMAGE_PARENT *mpDamage_parent; // +0x478
    unsigned char _pad_47c[0x4cd - 0x47c];
    signed char mMuteki_flag;       // +0x4cd

    int damage_check(unsigned int id, unsigned int flag);
};

extern classAUDIENCE DAT_004fe920;
extern classLOCKON_MAN DAT_004e7080;
extern DAMAGE_PARENT *DAT_004e6e60;
extern unsigned int DAT_00552230;
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);
void se_call(unsigned int id, unsigned int obj, float *pos, unsigned int a3, signed char a4,
             unsigned char a5);
void set_parts_disp(classMODEL *pModel, classWORK_CORE *pWork);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, int);

// Shows the parts for the current damage stage (mFree0); stage 3 and up
// is the broken model.
static inline void om03_parts_set(classOM *pOm)
{
    classMODEL *pModel = &pOm->mModel;

    if (pOm->mFree0 >= 3) {
        pModel->parts_disp_change(1, 21);
    } else {
        pOm->mKind = pOm->mFree0;
        set_parts_disp(pModel, (classWORK_CORE *)pOm);
    }
}

void om03_wait(classOM *pOm)
{
    sceVu0FVECTOR pos;
    int damage;
    unsigned char vib_size;
    int id;
    float ratio;
    DAMAGE_PARENT *pWep;

    damage = pOm->damage_check(0, 1);
    damage += pOm->damage_check(1, 1);
    if (damage) {
        if (pOm->mHit.get_hit_work_adr(0)->mResult & 0x8000000000000000) {
            id = 0;
        } else {
            id = 1;
        }
        sceVu0CopyVector(pos, pOm->mHit.get_hit_work_adr(id)->mHit_pos);
        ratio = 1.0f / pos[3];
        pos[0] *= ratio;
        pos[1] *= ratio;
        pos[2] *= ratio;
        pos[3] = 1.0f;
        Set_all_tbl_efc_pos(46, 0x800, pos);
        pOm->mMuteki_flag = 15;
        if (!(damage < pOm->mLife)) {
            pOm->mFree0 = 0;
            pOm->mModel.parts_disp_change(1, 21);
            DAT_00552230 |= 0x80;
            pWep = pOm->mpDamage_parent;
            if (pWep) {
                if (pWep->mType == 4 && pWep->mKind == 9) {
                    DAT_004fe920.cheer_cnt_add(-1, 0, 0, 68);
                    if (pWep->mpOwner && pWep->mpOwner->mType == 8 &&
                        pWep->mpOwner->mKind == 2) {
                        pOm->mCondition2 |= 0x2000000000;
                    }
                } else if (pOm->mpDamage_parent == DAT_004e6e60) {
                    DAT_004fe920.cheer_cnt_add(-1, 0, 0, 68);
                }
            }
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 2;
            pOm->mRno3 = 0;
            vib_size = 6;
            se_call(0x30b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
            Set_all_tbl_efc_pos(42, 0x800, pos);
        } else {
            pOm->mLife -= damage;
            if (pOm->mLife <= pOm->mLife_max >> 1) {
                pOm->mFree0 = 2;
                om03_parts_set(pOm);
                vib_size = 4;
            } else if (pOm->mLife <= pOm->mLife_max - (pOm->mLife_max >> 2)) {
                pOm->mFree0 = 1;
                om03_parts_set(pOm);
                vib_size = 4;
            } else {
                vib_size = 2;
            }
            se_call(0x3030b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
        }
        if (pOm->mpDamage_parent == DAT_004e6e60) {
            set_common_vib(&DAT_004b1ba4, 0, 5, (signed char)vib_size);
        }
    }
    DAT_004e7080.lockon_entry(&pOm->mLockon, 0);
}

#endif
