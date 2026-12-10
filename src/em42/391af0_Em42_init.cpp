// Recovered from em42.cpp: Em42_init at 0x391af0, 1012 bytes.
// group2 clean C: Em40_init layout; three get_hit_work_adr calls per loop pass

// Em42_init at 0x391af0, 1012 bytes.

#ifndef RECOVERED_EM42_INIT_CPP
#define RECOVERED_EM42_INIT_CPP

#include "include/vu0.h"

class classADJ_OBJ;
class classADJ_SCR;
class classADJ_SCR_CYLINDER;
class classADJ_SCR_MAN;
class classLOCKON;
class classHIT;
class classWORK_CORE;
class classOBJ_MODEL;
class classWEAPON;
class classEMNPC_EX;

struct HIT_WORK {
    unsigned char m0;
    unsigned char _pad_1[7];
    void *m8;
    unsigned char _pad_c[0x70 - 0xc];
    unsigned long m70;
    unsigned char _pad_78[0xb0 - 0x78];
    unsigned long mb0;
};

struct EM42_ADJ_BOX {
    float mMin[4];
    float mMax[4];
    unsigned char _pad_20[0];
};

struct EM42_ADJ_TBL {
    float mMin[4];
    float mMax[4];
    unsigned char _pad[0x20 - 0x20];
};

struct EM42_LOCKON_TBL {
    unsigned char m0;
    unsigned char m1;
    unsigned char _pad_2[2];
};

struct EM42_SHARE {
    unsigned char _pad_0[0x18];
    short mPart_hp[5];              // +0x18
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    unsigned char _pad_3;
    unsigned char mKind;            // +0x04
    unsigned char _pad_5[0x50 - 5];
    unsigned int m50;               // +0x50
    unsigned char _pad_54[0x90 - 0x54];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mOld_pos;         // +0xa0
    unsigned char _pad_b0[0xe0 - 0xb0];
    sceVu0FMATRIX *mpJnt_mat;       // +0xe0
    unsigned char _pad_e4[0x280 - 0xe4];
    unsigned char mAdj_obj[0x3b0 - 0x280]; // +0x280
    unsigned char mAdj_scr[0x430 - 0x3b0]; // +0x3b0
    unsigned char mHit[0x43c - 0x430];     // +0x430
    unsigned char mLockon[0x4ce - 0x43c];  // +0x43c
    unsigned char m4ce;             // +0x4ce
    unsigned char _pad_4cf[4];
    unsigned char m4d3;             // +0x4d3
    unsigned char _pad_4d4[0x534 - 0x4d4];
    classWEAPON *mpWeapon_1;        // +0x534
    classWEAPON *mpWeapon_2;        // +0x538
    classWEAPON *mpWeapon_3;        // +0x53c
    classWEAPON *mpWeapon_4;        // +0x540
    unsigned char _pad_544[4];
    classWEAPON *mpWeapon_0;        // +0x548
    unsigned char _pad_54c[0x698 - 0x54c];
    void *mpMove_func_adr;          // +0x698
    void *mpDamage_func_adr;        // +0x69c
    void *mpDie_func_adr;           // +0x6a0
    unsigned char _pad_6a4[0x6b8 - 0x6a4];
    void *mpAfter_prog_adr;         // +0x6b8
    unsigned char _pad_6bc[0x6c4 - 0x6bc];
    void *mpDamage_result_func_adr; // +0x6c4
    void *mpDamage_set_func_adr;    // +0x6c8
    unsigned char _pad_6cc[4];
    void *mpModel_ctrl_func_adr;    // +0x6d0
    unsigned char _pad_6d4[0x710 - 0x6d4];
    unsigned int mCtrl_attr;        // +0x710
    unsigned char _pad_714[0x720 - 0x714];
    unsigned int m720;              // +0x720
    unsigned char _pad_724[0x75e - 0x724];
    signed char m75e;               // +0x75e
    unsigned char _pad_75f[0x9a0 - 0x75f];
    unsigned char mEmnpc_free[1];   // +0x9a0
};

extern EM42_SHARE *DAT_004b1f0c __attribute__((section(".sdata")));
extern EM42_ADJ_TBL DAT_00439d60[3];
extern float DAT_00439de0[2][4];
extern int DAT_004c8a60;
extern EM42_LOCKON_TBL DAT_0047e4e0[5];

extern "C" void Human_init(classEMNPC_CORE *);
extern "C" void init(classADJ_OBJ *, classWORK_CORE *, int, unsigned int);
extern "C" void work_set(classADJ_OBJ *, float *, void *, float *);
extern "C" void FUN_001579c0(classADJ_SCR_CYLINDER *, classADJ_SCR_MAN *, float *, float *, int, void *);
extern "C" void work_entry(classADJ_SCR_CYLINDER *, float, float, float, float, float, float, int);
extern "C" void prepare(classADJ_SCR *);
extern "C" void *FUN_00173760(classLOCKON *, classOBJ_MODEL *, int);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void lockon_work_set(classLOCKON *, int, unsigned char, unsigned char, void *, void *, float);
extern "C" classWEAPON *weapon_equip(classEMNPC_CORE *, int, int, int, int, int, int);
extern "C" void Human_init_last(classEMNPC_CORE *);
extern "C" unsigned long guard_attr_get(classEMNPC_CORE *);

void em42_move(classEMNPC_CORE *);
void em42_damage(classEMNPC_EX *);
void em42_damage_set(classEMNPC_EX *, int);
void em42_damage_result_check(classEMNPC_CORE *);
void em42_die(classEMNPC_EX *);
void em42_model_ctrl(classEMNPC_EX *);
void em42_last_func(classEMNPC_CORE *);

void Em42_init(classEMNPC_CORE *pEm)
{
    int i;

    DAT_004b1f0c = (EM42_SHARE *)pEm->mEmnpc_free;
    pEm->m50 |= 0x40000;
    if (pEm->mId == 77 && pEm->mKind == 1) {
        pEm->m4d3 = 4;
    }
    Human_init(pEm);
    pEm->mpMove_func_adr = (void *)em42_move;
    pEm->mpDamage_func_adr = (void *)em42_damage;
    pEm->mpDamage_set_func_adr = (void *)em42_damage_set;
    pEm->mpDamage_result_func_adr = (void *)em42_damage_result_check;
    pEm->mpDie_func_adr = (void *)em42_die;
    pEm->mpModel_ctrl_func_adr = (void *)em42_model_ctrl;
    pEm->mpAfter_prog_adr = (void *)em42_last_func;
    pEm->m75e = -1;
    pEm->mCtrl_attr |= 2;
    init((classADJ_OBJ *)pEm->mAdj_obj, (classWORK_CORE *)pEm, 3, 576);
    for (i = 0; i < 3; i++) {
        work_set((classADJ_OBJ *)pEm->mAdj_obj, DAT_00439d60[i].mMin, pEm->mpJnt_mat[i + 7], DAT_00439d60[i].mMax);
    }
    FUN_001579c0((classADJ_SCR_CYLINDER *)pEm->mAdj_scr, (classADJ_SCR_MAN *)&DAT_004c8a60, pEm->mPos, pEm->mOld_pos, 2, pEm);
    work_entry((classADJ_SCR_CYLINDER *)pEm->mAdj_scr, DAT_00439de0[0][0], DAT_00439de0[0][1], DAT_00439de0[0][2], 0.0f, 0.0f, 80.0f, 0);
    work_entry((classADJ_SCR_CYLINDER *)pEm->mAdj_scr, DAT_00439de0[1][0], DAT_00439de0[1][1], DAT_00439de0[1][2], 0.0f, 0.0f, 250.0f, 0);
    prepare((classADJ_SCR *)pEm->mAdj_scr);
    if (!(pEm->mId == 77 && pEm->mKind == 1)) {
        if (FUN_00173760((classLOCKON *)pEm->mLockon, (classOBJ_MODEL *)pEm, 5)) {
            for (i = 0; i < 5; i++) {
                lockon_work_set((classLOCKON *)pEm->mLockon, i, DAT_0047e4e0[i].m0, DAT_0047e4e0[i].m1,
                                get_hit_work_adr((classHIT *)pEm->mHit, i + 1)->m8, 0, 10000.0f);
            }
        }
    }
    pEm->m720 = 0x8000000;
    if (pEm->mId == 66) {
        pEm->mpWeapon_0 = weapon_equip(pEm, 229, 0, 0, 11, 0, 2000);
        pEm->mpWeapon_1 = weapon_equip(pEm, 230, 0, 0, 6, 0, 1500);
        pEm->mpWeapon_2 = weapon_equip(pEm, 231, 0, 0, 7, 0, 1500);
        pEm->mpWeapon_3 = weapon_equip(pEm, 232, 0, 0, 8, 0, 1500);
        pEm->mpWeapon_4 = weapon_equip(pEm, 233, 0, 0, 9, 0, 1500);
    }
    Human_init_last(pEm);
    if (pEm->mId == 66) {
        pEm->m4ce = 1;
        DAT_004b1f0c->mPart_hp[0] = 2000;
        DAT_004b1f0c->mPart_hp[1] = 1500;
        DAT_004b1f0c->mPart_hp[2] = 1500;
        DAT_004b1f0c->mPart_hp[3] = 1500;
        DAT_004b1f0c->mPart_hp[4] = 1500;
    } else {
        pEm->m4ce = 0;
        DAT_004b1f0c->mPart_hp[0] = 0;
        DAT_004b1f0c->mPart_hp[1] = 0;
        DAT_004b1f0c->mPart_hp[2] = 0;
        DAT_004b1f0c->mPart_hp[3] = 0;
        DAT_004b1f0c->mPart_hp[4] = 0;
    }
    for (i = 0; i < 5; i++) {
        get_hit_work_adr((classHIT *)pEm->mHit, i)->m0 = 1;
        get_hit_work_adr((classHIT *)pEm->mHit, i)->m70 = guard_attr_get(pEm) | 0xc00000000000000UL;
        get_hit_work_adr((classHIT *)pEm->mHit, i)->mb0 = 0x100000000UL;
    }
}

#endif
