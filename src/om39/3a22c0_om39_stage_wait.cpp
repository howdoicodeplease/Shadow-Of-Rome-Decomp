// Recovered from om39.cpp: om39_stage_wait at 0x3a22c0, 1020 bytes.
// the attacker voice is a switch with 'default: case 0:' so the default gets its own label

// Recovered from om39.cpp: om39_stage_wait at 0x3a22c0, 1020 bytes.
// The breakable stage of object 39. Once (free 3 == 1) it registers its two
// collision boxes. A hit takes the damage off its life; a hit with a damage
// attribute also plays the spark effect and hit sound at the hit position,
// sets 10 invincible frames, and plays the attacker's hit voice. When the
// life runs out it sets its break flag, moves to state (1, 1, 2), shows the
// broken model, plays the collapse effect and removes the collision boxes.
// At four fifths of its life it switches to the cracked model. It stays a
// lock-on target throughout.

#ifndef RECOVERED_OM39_STAGE_WAIT_CPP
#define RECOVERED_OM39_STAGE_WAIT_CPP

#include "include/vu0.h"

class classWORK_CORE;
class classLOCKON_MAN;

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

struct HIT_WORK {
    unsigned char be_flag;          // +0x0
    unsigned char _pad_1[0x8f];
    sceVu0FVECTOR pos;              // +0x90
};

class classHIT {
public:
    unsigned long get_all_damage_attr(void);
    HIT_WORK *get_hit_work_adr(int);
};

class classLOCKON {
public:
    char pad0;
};

class classADJ_OBJ {
public:
    void free(void);
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x40 - 4];
    sceVu0FVECTOR mPos;             // +0x40 (the object's position)
    void set_parts_disp(classWORK_CORE *);
    void parts_disp_change(int, int);
};

struct DAMAGE_WORK;
struct DAMAGE_WORK {
    unsigned char _pad_0;
    unsigned char mKind;            // +0x1
    unsigned char mNo;              // +0x2
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x384 - 0xa0];
    DAMAGE_WORK *mpOwner;           // +0x384
};

struct OM39_FREE {
    unsigned char _pad_0[8];
    int mAdd_flag;                  // +0x8
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[0x14 - 5];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[3];
    unsigned char mFree3;           // +0x1b
    unsigned char _pad_1c[0x30 - 0x1c];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x50 - 0x38];
    classMODEL mModel;              // +0x50 (its mPos is the object's +0x90)
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mB2;                      // +0xb2
    unsigned char _pad_b4[0x280 - 0xb4];
    classADJ_OBJ mAdj_obj;          // +0x280
    unsigned char _pad_281[0x380 - 0x281];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x430 - 0x384];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x43c - 0x431];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x474 - 0x43d];
    DAMAGE_WORK *mpDamage_work;     // +0x474
    unsigned char _pad_478[0x4cd - 0x478];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x6b0 - 0x4ce];
    unsigned short mBreak_flag;     // +0x6b0
    unsigned char _pad_6b2[0x76c - 0x6b2];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    OM39_FREE mFree;                // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classLOCKON_MAN DAT_004e7080;
extern unsigned int DAT_00552264[];
extern float DAT_004831d0[4];

#define FLAG_SET(tbl, no) ((tbl)[(unsigned int)(no) >> 5] |= 1 << ((no) & 0x1f))

extern "C" int damage_check(classOM *, unsigned int, unsigned int);
void *Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call_setid_com(unsigned int, DAMAGE_WORK *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" int lockon_entry(classLOCKON_MAN *, classLOCKON *, unsigned char);

static inline void om39_adj_add(classOM *pOm)
{
    OM39_FREE *pOf = &pOm->mFree;
    sceVu0FVECTOR rad0 = { -45.0f, 0.0f, -45.0f, 1.0f };
    sceVu0FVECTOR rad1 = { 45.0f, 350.0f, 45.0f, 1.0f };

    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree, pOm->mModel.mPos,
                                    pOm->mB2, rad0, rad1, 0, 0);
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree + 1, pOm->mModel.mPos,
                                    pOm->mB2, rad0, rad1, 16, 0);
        pOm->mAdj_obj.free();
        pOf->mAdd_flag = 1;
    }
}

static inline void om39_adj_remove(classOM *pOm)
{
    OM39_FREE *pOf = &pOm->mFree;

    if (pOf->mAdd_flag && pOm->mpFree) {
        DAT_004c8a60.remove_add_model(pOm->mpFree);
        DAT_004c8ad0.remove_add_model(pOm->mpFree + 1);
        pOf->mAdd_flag = 0;
    }
}

void om39_stage_wait(classOM *pOm)
{
    sceVu0FVECTOR pos;
    OM39_FREE *pOf = &pOm->mFree;
    classMODEL *pMod = &pOm->mModel;
    int damage;
    unsigned long attr;
    DAMAGE_WORK *pDmg;

    if (pOm->mFree3 == 1) {
        om39_adj_add(pOm);
    }
    attr = pOm->mHit.get_all_damage_attr();
    damage = damage_check(pOm, 0, 1);
    if (damage) {
        pOm->mLife -= (short)damage;
        if (attr & 0x1ff) {
            sceVu0CopyVector(pos, pOm->mHit.get_hit_work_adr(0)->pos);
            *(float *)0x700002e0 = 1.0f / pos[3];
            pos[0] *= *(float *)0x700002e0;
            pos[1] *= *(float *)0x700002e0;
            pos[2] *= *(float *)0x700002e0;
            pos[3] = 1.0f;
            Set_all_tbl_efc_pos(45, 0x100800, pos);
            se_call(0x1390b00, pOm, pOm->mModel.mPos, 0, 0, 0);
            pOm->mCondition2 |= 1;
            pOm->mMuteki_flag = 10;
            pDmg = pOm->mpDamage_work;
            switch (pDmg->mKind) {
            case 4:
                if (pDmg->mpOwner) {
                    switch (pDmg->mpOwner->mKind) {
                    default:
                    case 0:
                        se_call_setid_com(0x16000600, pDmg, pDmg->mKind, pDmg->mNo, pDmg->mPos, 0, 0, 0);
                        break;
                    case 2:
                        se_call_setid_com(0x34000600, pDmg, pDmg->mKind, pDmg->mNo, pDmg->mPos, 0, 0, 0);
                        break;
                    }
                }
                break;
            }
        }
        if (pOm->mLife <= 0) {
            if (pOm->mBreak_flag) {
                FLAG_SET(DAT_00552264, pOm->mBreak_flag);
            }
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 2;
            pOm->mRno3 = 0;
            pMod->mFlag &= ~0x40000;
            pMod->mFlag |= 0x800;
            Vu0AddVector(pos, pMod->mPos, DAT_004831d0);
            Set_all_tbl_efc_pos(42, 0x100800, pos);
            om39_adj_remove(pOm);
            pOm->mCondition2 |= 32UL << 32;
        } else if (pOm->mLife <= pOm->mLife_max * 4 / 5) {
            pOm->mKind = 1;
            pMod->set_parts_disp((classWORK_CORE *)pOm);
            pMod->parts_disp_change(0, 21);
        }
    }
    lockon_entry(&DAT_004e7080, &pOm->mLockon, 0);
}

#endif
