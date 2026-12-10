// Recovered from em0f.cpp: Em0f_init at 0x3c8430, 676 bytes.

#ifndef RECOVERED_EM0F_INIT_CPP
#define RECOVERED_EM0F_INIT_CPP

// Recovered from em0f.cpp: Em0f_init at 0x3c8430, 676 bytes.
// Sets up enemy 0f: installs its handlers and control flags. A placed copy
// (control type 0) only leaves the enemy counts and takes its default group
// and map colour. Otherwise it is made invincible, gets a random life from the
// life table, the map colour of group 5, and a body box and a tetra hit box.
// Then it loads its weapon motions, equips its weapon when it has one, and
// sets a lock-on point above its position. In stage 201 it gets an extra flag.

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_CORE;
class classWEAPON;
struct LOCKON_WORK;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float (*pMat)[4][4], float *rad0, float *rad1, int type,
                                 int noadj_flag);
    unsigned int *add_tetra_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                  float *pos, int rot, float *rad0, float *rad1, int type,
                                  int noadj_flag);
};

class classLOCKON {
public:
    LOCKON_WORK *init(classOBJ_MODEL *pMod, int num);
    LOCKON_WORK *lockon_work_set(int no, unsigned char type, unsigned char jnt,
                                 float (*pMat)[4][4], float (*pPos)[4], float size);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x10];
    unsigned char mCtrl_type;       // +0x10
    unsigned char _pad_11[4];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char mFree1;           // +0x19
    unsigned char _pad_1a[0x36];
    unsigned int mFlag;             // +0x50
    unsigned char _pad_54[0xc];
    float mMat[3][4] __attribute__((aligned(16))); // +0x60
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x24c];
    float mHeight;                  // +0x300
    unsigned char _pad_304[0x7c];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0xb8];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x13];
    unsigned char mChar_group;      // +0x450
    unsigned char _pad_451[0x7c];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[5];
    signed char mMap_color;         // +0x4d3

    void com_wep_motion_adrs_set();
    classWEAPON *weapon_equip(int wep_id, int type, int kind, int parent_no, float (*pos)[4], int life);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    unsigned char _pad_4e0[0x698 - 0x4e0];
    void *mpMove_func_adr;          // +0x698
    void *mpDamage_func_adr;        // +0x69c
    void *mpDie_func_adr;           // +0x6a0
    unsigned char _pad_6a4[0x10];
    void *mpQuit_func_adr;          // +0x6b4
    unsigned char _pad_6b8[0x10];
    void *mpDamage_set_func_adr;    // +0x6c8
    unsigned char _pad_6cc[0x44];
    unsigned int mCtrl_attr;        // +0x710
    unsigned char _pad_714[0x9a0 - 0x714];
    unsigned char mEmnpc_free[96];  // +0x9a0
};

class classENEMY_MAN {
public:
    void set_num_remove(classEMNPC_CORE *pEm);
    void live_num_remove(classEMNPC_CORE *pEm);
};

struct EM0F_FREE {
    sceVu0FVECTOR mLock_pos;        // +0x0
    ADJ_SCR_PRIM_HANDLE mCube;      // +0x10
    ADJ_SCR_PRIM_HANDLE mTetra;     // +0x1c
    unsigned char mAdj_flag;        // +0x28
};

extern classENEMY_MAN DAT_004e7ce0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern short DAT_0043b090[16];
extern float DAT_00484e20[4];
extern float DAT_00484e30[4];
extern float DAT_00484e40[4];
extern unsigned short DAT_004be2e8;
extern int DAT_004ec270;

void em0f_move(classEMNPC_CORE *pEm);
void em0f_damage(classEMNPC_CORE *pEm);
void em0f_damage_set(classEMNPC_CORE *pEm, int);
void em0f_die(classEMNPC_CORE *pEm);
void em0f_quit(classEMNPC_CORE *pEm);

void Em0f_init(classEMNPC_CORE *pEm)
{
    EM0F_FREE *pFree;
    sceVu0FVECTOR pos;

    pFree = (EM0F_FREE *)pEm->mEmnpc_free;
    pEm->mpMove_func_adr = (void *)em0f_move;
    pEm->mpDamage_func_adr = (void *)em0f_damage;
    pEm->mpDamage_set_func_adr = (void *)em0f_damage_set;
    pEm->mpDie_func_adr = (void *)em0f_die;
    pEm->mpQuit_func_adr = (void *)em0f_quit;
    pEm->mCtrl_attr |= 0xc205;
    if (pEm->mCtrl_type == 0) {
        DAT_004e7ce0.set_num_remove(pEm);
        DAT_004e7ce0.live_num_remove(pEm);
        if (pEm->mChar_group == 0) {
            pEm->mChar_group = 4;
        }
        pEm->mMap_color = 5;
    } else {
        pEm->mMuteki_flag = -1;
        pEm->mLife_max = pEm->mLife = DAT_0043b090[(DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5) & 0xf];
        if (pEm->mChar_group == 5) {
            pEm->mMap_color = 5;
        } else {
            pEm->mMap_color = 0;
        }
        DAT_004c8a60.add_cube_model((classWORK_CORE *)pEm, &pFree->mCube, (float (*)[4][4])pEm->mMat,
                                    DAT_00484e20, DAT_00484e40, 32, 0);
        sceVu0CopyVector(pos, pEm->mPos);
        pos[1] += DAT_00484e40[1];
        DAT_004c8a60.add_tetra_model((classWORK_CORE *)pEm, &pFree->mTetra, pos, pEm->mDir_y,
                                     DAT_00484e30, DAT_00484e40, 32, 1);
        pFree->mAdj_flag = 1;
    }
    pEm->com_wep_motion_adrs_set();
    if (pEm->mFree0 != 0) {
        pEm->weapon_equip(pEm->mFree1, 0, 0, 0, 0, -1);
    }
    pEm->mLockon.init((classOBJ_MODEL *)pEm, 1);
    Vu0CopyVector(pFree->mLock_pos, pEm->mPos);
    pFree->mLock_pos[1] += 0.7f * pEm->mHeight;
    pEm->mLockon.lockon_work_set(0, 3, 0, 0, &pFree->mLock_pos, 200.0f);
    if (DAT_004be2e8 == 201) {
        pEm->mFlag |= 0x40000;
    }
    pEm->mRno1 = 1;
    pEm->mRno2 = 0;
    pEm->mRno3 = 0;
}

#endif
