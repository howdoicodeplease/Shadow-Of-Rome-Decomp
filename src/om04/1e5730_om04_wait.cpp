// Recovered from om04.cpp: om04_wait at 0x1e5730, 1112 bytes.
// om04 door wait

// Recovered from om04.cpp: om04_wait at 0x1e5730, 1112 bytes.
// The om04 door waits closed. When event 28 opens it, it raises the open
// flag, shows message 2, switches to its broken parts, rumbles, plays the
// open sound, drops its floor and wall handles, suspends its route block
// and action attribute and leaves lock-on. A locked door shows message 1
// or 3. Otherwise it takes hits: past its life it breaks like the open
// case, and at half and quarter life it moves to the next damage stage.

#ifndef RECOVERED_OM04_WAIT_CPP
#define RECOVERED_OM04_WAIT_CPP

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
    void free();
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

class classLOCKON_FREE;
struct ADJ_SCR_PRIM_HANDLE;
struct ACT_ATR_PARAM;
class classOM;

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

class classACT_ATR {
public:
    int hit_delete(ACT_ATR_PARAM *pAa);
};

class classMESSAGE {
public:
    int queue(short no, unsigned char pri, unsigned int flag);
};

class classWORLD_ROUTE {
public:
    int area_rect_suspend_set(int flag, int area_no, float (*mat)[4], float *rad0, float *rad1);
};

// The door's scene hooks: its two floor/wall handles and its action
// attribute.
struct OM04_FREE {
    unsigned char _pad_0[0xc];
    ACT_ATR_PARAM *mpAtr;           // +0xc
    unsigned char mAdj_flag;        // +0x10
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
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpMatrix)[4];           // +0xe0
    unsigned char _pad_e4[0x380 - 0xe4];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x430 - 0x384];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xb];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x478 - 0x43d];
    void *mpDamage_parent;          // +0x478
    unsigned char _pad_47c[0x4cd - 0x47c];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x5a0 - 0x4ce];
    unsigned char mOpen_flag;       // +0x5a0
    unsigned char _pad_5a1;
    unsigned short mEvent;          // +0x5a2
    unsigned char _pad_5a4[4];
    short mShake;                   // +0x5a8
    unsigned char _pad_5aa[0x76c - 0x5aa];
    ADJ_SCR_PRIM_HANDLE *mpAdj;     // +0x76c
    unsigned char _pad_770[0x10];
    OM04_FREE mFree;                // +0x780

    int damage_check(unsigned int id, unsigned int flag);
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classWORLD_ROUTE DAT_00526f50;
extern classLOCKON_MAN DAT_004e7080;
extern void *DAT_004e6e60;
extern unsigned int DAT_00552230;
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);
void se_call(unsigned int id, unsigned int obj, float *pos, unsigned int a3, signed char a4,
             unsigned char a5);
void se_call_obj_door(unsigned char se_type, unsigned int dis_id);
void set_parts_disp(classMODEL *pModel, classWORK_CORE *pWork);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, int);

// Shows the parts for the current damage stage (mFree0); stage 3 and up
// is the broken model.
static inline void om04_parts_set(classOM *pOm)
{
    classMODEL *pModel = &pOm->mModel;

    if (pOm->mFree0 >= 3) {
        pModel->parts_disp_change(1, 21);
    } else {
        pOm->mKind = pOm->mFree0;
        set_parts_disp(pModel, (classWORK_CORE *)pOm);
    }
}

void om04_wait(classOM *pOm)
{
    OM04_FREE *pFree = &pOm->mFree;
    sceVu0FVECTOR pos;
    int damage;
    unsigned char vib_size;
    float ratio;
    OM04_FREE *pOf;

    switch (pOm->mRno3) {
    case 0:
        if (pOm->mEvent == 28) {
            DAT_00552230 |= 0x80;
            DAT_004f0830.queue(2, 255, 0);
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 1;
            pOm->mRno3 = 0;
            om04_parts_set(pOm);
            set_common_vib(&DAT_004b1ba4, 0, 5, 1);
            se_call(0x160c00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
            pOf = &pOm->mFree;
            if (pOm->mFree.mAdj_flag) {
                if (pOm->mpAdj) {
                    DAT_004c8a60.remove_add_model(pOm->mpAdj);
                    DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)((char *)pOm->mpAdj + 12));
                    pOf->mAdj_flag = 0;
                }
            }
            {
                sceVu0FVECTOR rad0;
                sceVu0FVECTOR rad1;

                rad0[0] = -97.0f;
                rad0[1] = 0.0f;
                rad0[2] = -12.0f;
                rad0[3] = 1.0f;
                rad1[0] = 97.0f;
                rad1[1] = 298.0f;
                rad1[2] = 12.0f;
                rad1[3] = 1.0f;
                DAT_00526f50.area_rect_suspend_set(0, -1, pOm->mpMatrix, rad0, rad1);
            }
            if (pFree->mpAtr) {
                DAT_004e8080.hit_delete(pFree->mpAtr);
                pFree->mpAtr = 0;
            }
            pOm->mLockon.free();
            return;
        }
        if (pOm->mOpen_flag & 3) {
            if (pOm->mFree0 == 0) {
                DAT_004f0830.queue(1, 255, 0);
            } else {
                DAT_004f0830.queue(3, 255, 0);
            }
            return;
        }
        damage = pOm->damage_check(0, 1);
        if (damage) {
            pOm->mMuteki_flag = 10;
            sceVu0CopyVector(pos, pOm->mHit.get_hit_work_adr(0)->mHit_pos);
            ratio = 1.0f / pos[3];
            pos[0] *= ratio;
            pos[1] *= ratio;
            pos[2] *= ratio;
            pos[3] = 1.0f;
            Set_all_tbl_efc_pos(46, 0x800, pos);
            if (pOm->mLife <= damage) {
                pOm->mShake = 0;
                pOm->mMuteki_flag = 20;
                pOm->mFree0 = 0;
                pOm->mModel.parts_disp_change(1, 21);
                DAT_00552230 |= 0x80;
                vib_size = 6;
                se_call_obj_door(0, (unsigned int)pOm);
                pOm->mRno0 = 1;
                pOm->mRno1 = 1;
                pOm->mRno2 = 2;
                pOm->mRno3 = 0;
                if (pFree->mpAtr) {
                    DAT_004e8080.hit_delete(pFree->mpAtr);
                    pFree->mpAtr = 0;
                }
                Set_all_tbl_efc_pos(43, 0x800, pos);
            } else {
                pOm->mLife -= damage;
                vib_size = 2;
                if (pOm->mFree0 == 0 && pOm->mLife <= pOm->mLife_max >> 1) {
                    vib_size = 4;
                    pOm->mFree0++;
                    pOm->mShake = 0;
                } else if (pOm->mFree0 == 1 && pOm->mLife <= pOm->mLife_max >> 2) {
                    vib_size = 4;
                    pOm->mFree0++;
                    pOm->mShake = 0;
                }
                om04_parts_set(pOm);
                pOm->mRno0 = 1;
                pOm->mRno1 = 1;
                pOm->mRno2 = 3;
                pOm->mRno3 = 0;
                se_call_obj_door(3, (unsigned int)pOm);
            }
            if (pOm->mpDamage_parent == DAT_004e6e60) {
                set_common_vib(&DAT_004b1ba4, 0, 5, (signed char)vib_size);
            }
        }
        break;
    case 1:
        break;
    }
    DAT_004e7080.lockon_entry(&pOm->mLockon, 0);
}

#endif
