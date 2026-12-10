// Recovered from em06.cpp: em2f_weapon_release at 0x2b2570, 532 bytes.
// em2f weapon release; named seed

#ifndef RECOVERED_EM2F_WEAPON_RELEASE_CPP
#define RECOVERED_EM2F_WEAPON_RELEASE_CPP

// Recovered from em2f.cpp: em2f_weapon_release at 0x2b2570, 532 bytes.
// Throws the weapon em2f is holding towards the player: the aim is the
// direction to the player, flattened in the enemy's own frame, scaled to
// 350 units and scattered by up to 300 units in x and z.

#include "include/vu0.h"

class classCHARACTER;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
};

class classWEAPON {
public:
    unsigned char _pad_0[0xb2];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0x384 - 0xb4];
    classOBJ_MODEL * mpParent;     // +0x384
    unsigned char _pad_388[0x397 - 0x388];
    signed char mParent_jnt_status; // +0x397
};

struct EM06_FREE {
    unsigned char _pad_0[0x18];
    classWEAPON * pWep;            // +0x18
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0x504 - 0xb4];
    float m504;                    // +0x504
    float m508;                    // +0x508
    unsigned char _pad_50c[0x9a0 - 0x50c];
    EM06_FREE mFree;               // +0x9a0
};

struct PL_LIST {
    unsigned char _pad_0[4];
    classOBJ_MODEL * pPl;          // +0x4
};

struct WORK_MAN {
    unsigned char _pad_0[0x3a4];
    PL_LIST * pPl_list;            // +0x3a4
};

extern WORK_MAN * DAT_004b1d80 __attribute__((section(".sdata")));
// Table of 64 random fractions in [0, 1).
extern float DAT_004272f0[64];

extern "C" void RotVectorY(float *, float *, short);
extern "C" int weapon_throw_spd_set(classCHARACTER *, float *, classWEAPON *, float *, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);

// Shared pseudo-random seed at 0x4ec270, stepped in place as one
// assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void em2f_weapon_release(classEMNPC_EX * pEm)
{
    EM06_FREE * pFree;
    sceVu0FVECTOR pos = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0FVECTOR dir_vec;
    sceVu0FVECTOR Em_dir;
    classOBJ_MODEL * pPl;
    int dir;

    pFree = &pEm->mFree;
    if (pFree->pWep && pFree->pWep->mParent_jnt_status == 2 &&
        pFree->pWep->mpParent == (classOBJ_MODEL *)pEm) {
        pPl = DAT_004b1d80->pPl_list->pPl;
        dir = pEm->mDir_y;
        Em_dir[0] = pPl->mPos[0] - pEm->mPos[0];
        Em_dir[1] = 0.0f;
        Em_dir[2] = pPl->mPos[2] - pEm->mPos[2];
        Em_dir[3] = 1.0f;
        RotVectorY(Em_dir, Em_dir, -dir);
        Em_dir[2] = 0.0f;
        RotVectorY(Em_dir, Em_dir, dir);
        sceVu0Normalize(Em_dir, Em_dir);
        sceVu0ScaleVector(Em_dir, Em_dir, 350.0f);
        dir_vec[0] = Em_dir[0] + 600.0f * DAT_004272f0[RAND_STEP() & 0x3f] - 300.0f;
        dir_vec[2] = Em_dir[2] + 600.0f * DAT_004272f0[RAND_STEP() & 0x3f] - 300.0f;
        dir_vec[1] = 0.0f;
        dir_vec[3] = 0.0f;
        sceVu0AddVector(pos, pEm->mPos, dir_vec);
        weapon_throw_spd_set((classCHARACTER *)pEm, pos, pFree->pWep, &pEm->m504, &pEm->m508);
        pFree->pWep->mDir_y = Dir_get(pEm->mPos[0], pEm->mPos[2], pos[0], pos[2]);
        throw_param_set(pFree->pWep, 6, 0);
        pFree->pWep = 0;
    }
}

#endif
