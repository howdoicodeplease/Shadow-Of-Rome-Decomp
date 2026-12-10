// Recovered from em47.cpp: Em47_init at 0x3d0f10, 524 bytes.
// Em47_init

#ifndef RECOVERED_EM47_INIT_CPP
#define RECOVERED_EM47_INIT_CPP

// Recovered from em47.cpp: Em47_init at 0x3d0f10, 524 bytes. Sets up
// enemy 47. As a normal enemy it is set up as a human with enemy 47's
// motion, move, action, attack and preset routines and damage handlers.
// As a controlled one it gets its own move routine and the damage
// handlers, spawns object (8, 194) at its starting position facing its
// way and linked to it, and goes straight to its main state. Either way
// it gets six object collision boxes, a scenery cylinder from the shared
// size, a lock-on range of 300 and map colour 4.

#include "include/vu0.h"

class classADJ_OBJ;
class classADJ_SCR_CYLINDER;
class classADJ_SCR_MAN;
class classEMNPC_EX;
class classEM_CTRLCODE;
class classLOCKON;
class classWORK_CORE;
class classWORK_MAN;
struct ADJ_OBJ_WORK;
struct ADJ_SCR_FORM_WORK;

struct LOCKON_WORK {
    unsigned char _pad_0[0x30];
    float mRange;                  // +0x30
};

struct EM47_ADJ_BOX {
    sceVu0FVECTOR mMin;            // +0x00
    sceVu0FVECTOR mMax;            // +0x10
};

class classEMNPC_CORE;

class classOM {
public:
    unsigned char _pad_0[5];
    unsigned char m5;              // +0x05
    unsigned char _pad_6[0x390 - 6];
    sceVu0FVECTOR mInit_pos;       // +0x390
    short mInit_dir[3];            // +0x3a0
    unsigned char _pad_3a6[0x514 - 0x3a6];
    classEMNPC_CORE * mpParent;    // +0x514
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x10];
    unsigned char mCtrl_type;      // +0x10
    unsigned char _pad_11[0x15 - 0x11];
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR mPos;            // +0x90
    sceVu0FVECTOR mOld_pos;        // +0xa0
    unsigned char _pad_b0[0x280 - 0xb0];
    unsigned char mAdj_obj[0x390 - 0x280]; // +0x280
    sceVu0FVECTOR mInit_pos;       // +0x390
    short mInit_dir[3];            // +0x3a0
    unsigned char _pad_3a6[0x3b0 - 0x3a6];
    unsigned char mAdj_scr[0x43c - 0x3b0]; // +0x3b0
    unsigned char mLockon[0x4d3 - 0x43c]; // +0x43c
    signed char mMap_color;        // +0x4d3
    unsigned char _pad_4d4[0x698 - 0x4d4];
    void * mpMove_func_adr;        // +0x698
    void * mpDamage_func_adr;      // +0x69c
    unsigned char _pad_6a0[0x6c8 - 0x6a0];
    void * mpDamage_set_func_adr;  // +0x6c8
    unsigned char _pad_6cc[0x710 - 0x6cc];
    unsigned int mCtrl_attr;       // +0x710
    unsigned char _pad_714[0xa00 - 0x714];
    classEM_CTRLCODE * mpCtrlcode; // +0xa00
    unsigned char _pad_a04[0xa24 - 0xa04];
    int ma24;                      // +0xa24
};

extern int DAT_004e69e0;
extern EM47_ADJ_BOX DAT_0043a1f0[6];
extern float DAT_0043a2b0[3];
extern int DAT_004c8a60;

extern "C" void em47_mot_set(void);
extern "C" void em47_move00(void);
extern "C" void em47_action_ex_entrypoint(void);
extern "C" void em47_attack_entrypoint(void);
extern "C" void em47_emc_preset_func(void);
extern "C" void em47_damage(void);
extern "C" void em47_damage_set(void);
extern "C" void func_3d0e50(void);

extern "C" void Human_init(classEMNPC_EX *);
extern "C" void Human_motion_set_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_each_move_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_action_ex_func_entry(classEMNPC_EX *, void *);
extern "C" void Human_attack_func_entry(classEMNPC_EX *, void *);
extern "C" void preset_func_entry(classEM_CTRLCODE *, void *);
extern "C" void Human_init_last(classEMNPC_EX *);
extern "C" classOM * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" ADJ_OBJ_WORK * init(classADJ_OBJ *, classWORK_CORE *, int, unsigned int);
extern "C" ADJ_OBJ_WORK * work_set(classADJ_OBJ *, float *, void *, float *);
extern "C" void FUN_001579c0(classADJ_SCR_CYLINDER *, classADJ_SCR_MAN *, float *, float *, int, void *);
extern "C" ADJ_SCR_FORM_WORK * work_entry(classADJ_SCR_CYLINDER *, float, float, float, float, float, float, int);
extern "C" LOCKON_WORK * get_hit_work_adr(classLOCKON *, int);

void Em47_init(classEMNPC_CORE * pEm)
{
    int i;
    classOM * pOm;
    LOCKON_WORK * pLwork;

    if (!pEm->mCtrl_type) {
        Human_init((classEMNPC_EX *)pEm);
        Human_motion_set_func_entry((classEMNPC_EX *)pEm, (void *)em47_mot_set);
        Human_each_move_func_entry((classEMNPC_EX *)pEm, (void *)em47_move00);
        Human_action_ex_func_entry((classEMNPC_EX *)pEm, (void *)em47_action_ex_entrypoint);
        Human_attack_func_entry((classEMNPC_EX *)pEm, (void *)em47_attack_entrypoint);
        preset_func_entry(pEm->mpCtrlcode, (void *)em47_emc_preset_func);
        pEm->mpDamage_func_adr = (void *)em47_damage;
        pEm->mpDamage_set_func_adr = (void *)em47_damage_set;
        pEm->ma24 = 5;
        Human_init_last((classEMNPC_EX *)pEm);
    } else {
        pEm->mpMove_func_adr = (void *)func_3d0e50;
        pEm->mpDamage_func_adr = (void *)em47_damage;
        pEm->mpDamage_set_func_adr = (void *)em47_damage_set;
        pOm = malloc((classWORK_MAN *)&DAT_004e69e0, 8, 194, 0, 0);
        pOm->m5 = 1;
        sceVu0CopyVector(pOm->mInit_pos, pEm->mInit_pos);
        pOm->mInit_dir[0] = 0;
        pOm->mInit_dir[1] = pEm->mInit_dir[1];
        pOm->mInit_dir[2] = 0;
        pOm->mpParent = pEm;
        pEm->mRno1 = 1;
        pEm->mRno2 = 0;
        pEm->mRno3 = 0;
    }
    pEm->mCtrl_attr |= 2;
    init((classADJ_OBJ *)pEm->mAdj_obj, (classWORK_CORE *)pEm, 6, 608);
    for (i = 0; i < 6; i++) {
        work_set((classADJ_OBJ *)pEm->mAdj_obj, DAT_0043a1f0[i].mMin, 0, DAT_0043a1f0[i].mMax);
    }
    FUN_001579c0((classADJ_SCR_CYLINDER *)pEm->mAdj_scr, (classADJ_SCR_MAN *)&DAT_004c8a60, pEm->mPos, pEm->mOld_pos, 1, pEm);
    work_entry((classADJ_SCR_CYLINDER *)pEm->mAdj_scr, DAT_0043a2b0[0], DAT_0043a2b0[1], DAT_0043a2b0[2], 0.0f, 0.0f, 0.0f, 0);
    pLwork = get_hit_work_adr((classLOCKON *)pEm->mLockon, 0);
    if (pLwork) {
        pLwork->mRange = 300.0f;
    }
    pEm->mMap_color = 4;
}

#endif
