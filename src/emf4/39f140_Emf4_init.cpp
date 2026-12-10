// Recovered from emf4.cpp: Emf4_init at 0x39f140, 264 bytes.
// emf4 init: handlers, adjust box, weapon 130

#ifndef RECOVERED_EMF4_INIT_CPP
#define RECOVERED_EMF4_INIT_CPP

// Recovered from emf4.cpp: Emf4_init at 0x39f140, 264 bytes.
// Places the emf4 enemy, installs its move/damage/die handlers, sets up
// its screen-adjust box and equips weapon 130.

#include "include/vu0.h"

class classEMNPC_EX;
class classWEAPON;
struct ADJ_OBJ_WORK;

class classADJ_OBJ {
public:
    ADJ_OBJ_WORK * work_set(float (*pSize)[4], float (*pMat)[4][4], float (*pOffset)[4]);
    void prepare(void);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;             // +0x015
    unsigned char _pad_16[0x20 - 0x16];
    unsigned long mCondition;        // +0x020
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;              // +0x090
    unsigned char _pad_a0[0x272 - 0xa0];
    short mTimer1;                   // +0x272
    unsigned char _pad_274[0x280 - 0x274];
    classADJ_OBJ mAdj_obj;           // +0x280
    classWEAPON * weapon_equip(int wep_id, int type, int kind, int parent_no, float (*pos)[4], int life);
};

struct EMF4_FREE {
    unsigned char _pad_0[0x10];
    int m10;                         // +0x10
    unsigned char _pad_14[4];
    unsigned char m18;               // +0x18
    unsigned char m19;               // +0x19
    signed char m1a;                 // +0x1a
};

class classEMNPC_CORE : public classCHARACTER {
public:
    // The base part ends at 0x290 (MWCC pads it to 16 bytes).
    unsigned char _pad_290[0x698 - 0x290];
    void * mpMove_func_adr;          // +0x698
    void * mpDamage_func_adr;        // +0x69c
    void * mpDie_func_adr;           // +0x6a0
    unsigned char _pad_6a4[0x6c8 - 0x6a4];
    void * mpDamage_set_func_adr;    // +0x6c8
    unsigned char _pad_6cc[0x710 - 0x6cc];
    unsigned int mCtrl_attr;         // +0x710
    unsigned char _pad_714[0x9a0 - 0x714];
    signed char mEmnpc_free[96];     // +0x9a0
};

void emf4_move(classEMNPC_EX * pEm);
void emf4_damage(classEMNPC_EX * pEm);
void emf4_die(classEMNPC_EX * pEm);
void emf4_damage_set(classEMNPC_EX * pEm, int);

void Emf4_init(classEMNPC_CORE * pEm)
{
    EMF4_FREE * pOf;

    pOf = (EMF4_FREE *)pEm->mEmnpc_free;
    pEm->mPos[0] = 97250.0f;
    pEm->mPos[2] = 103500.0f;
    pEm->mpMove_func_adr = (void *)emf4_move;
    pEm->mpDamage_func_adr = (void *)emf4_damage;
    pEm->mpDamage_set_func_adr = (void *)emf4_damage_set;
    pEm->mpDie_func_adr = (void *)emf4_die;
    sceVu0FVECTOR size = {30.0f, 200.0f, 0.0f, 0.0f};
    sceVu0FVECTOR ofs = {0.0f, -90.0f, 0.0f, 0.0f};
    pEm->mAdj_obj.work_set((float (*)[4])size, 0, (float (*)[4])ofs);
    pEm->mAdj_obj.prepare();
    pEm->weapon_equip(130, 0, 0, 11, 0, -1);
    pOf->m10 = 0;
    pEm->mTimer1 = 0;
    pOf->m18 = 0;
    pOf->m19 = 0;
    pOf->m1a = -1;
    pEm->mCtrl_attr |= 0x20;
    pEm->mRno1 = 1;
    pEm->mCondition |= 2;
}

#endif
