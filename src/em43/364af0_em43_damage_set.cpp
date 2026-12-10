// Recovered from em43.cpp: em43_damage_set at 0x364af0, 600 bytes.
// em43_damage_set

#ifndef RECOVERED_EM43_DAMAGE_SET_CPP
#define RECOVERED_EM43_DAMAGE_SET_CPP

// Recovered from em43.cpp: em43_damage_set at 0x364af0, 600 bytes. The em43
// enemy taking a hit. With no life left (and not already dying twice) it
// starts dying. Otherwise most hits play the hit sound, spray effect 49 at
// the root joint, make it drop its weapon (the second one first), and set
// the common damage reaction facing away from the hit; returns 1 then.
// Hit 13 only clears the hold-damage flag.

#include "include/vu0.h"

class classEFFECT;
class classEMNPC_CORE;
class classOBJ_MODEL;
class classWEAPON;

struct EM43_FREE {
    unsigned char _pad_0[0x45];
    unsigned char m45;               // +0x45
    unsigned char m46;               // +0x46
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;                    // +0x090
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpMtx)[4][4];                  // +0x0e0
    unsigned char _pad_e4[0x382 - 0xe4];
    short mLife;                           // +0x382
    unsigned char _pad_384[0x468 - 0x384];
    unsigned short mDamage_dir;            // +0x468
    unsigned char _pad_46a[0x48c - 0x46a];
    signed char mHold_damage_flag;         // +0x48c
    unsigned char _pad_48d[0x51c - 0x48d];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x710 - 0x524];
    unsigned int mCtrl_attr;               // +0x710
    unsigned char _pad_714[0x720 - 0x714];
    unsigned int mDamage_mask_flag;        // +0x720
    unsigned char _pad_724[0x733 - 0x724];
    signed char mDamage_blood_type;        // +0x733
    unsigned char _pad_734[0x77e - 0x734];
    unsigned char mDie_cnt;                // +0x77e
    unsigned char _pad_77f[0x9a0 - 0x77f];
    EM43_FREE mFree;                       // +0x9a0
};

extern "C" void die_start(classEMNPC_CORE *, int);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" classEFFECT * Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" int Dir_base_get(void *, int);
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);

int em43_damage_set(classEMNPC_EX * pEm, int dmg_id)
{
    EM43_FREE * pFree = &pEm->mFree;
    sceVu0FVECTOR pos;

    if (pEm->mLife < 0 && pEm->mDie_cnt < 2) {
        die_start((classEMNPC_CORE *)pEm, 1);
        return 0;
    }
    pFree->m45 = 1;
    pFree->m46 = 1;
    pEm->mDamage_mask_flag = 0x8000000;
    switch (dmg_id) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 14: case 15: case 16:
    case 17: case 18: case 19: case 20: case 21: case 23: case 24:
    case 27: case 25:
        if (pEm->mCtrl_attr & 0x200UL) {
            pEm->mDamage_blood_type = -1;
        }
        se_call(0x543090e, pEm, pEm->mPos, 0, 0, 0);
        sceVu0CopyVector(pos, pEm->mpMtx[0][3]);
        Set_tbl_efc_pos(49, 1, 0x40800, pos);
        if (pEm->mpWeapon[1]) {
            throw_param_set(pEm->mpWeapon[1], -1, 0);
        } else if (pEm->mpWeapon[0]) {
            throw_param_set(pEm->mpWeapon[0], -1, 0);
        }
        Human_com_damage_set(pEm, 60, Dir_base_get(pEm->mpMtx, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        return 1;
    case 13:
        pEm->mHold_damage_flag = 0;
        return 0;
    case 128:
        break;
    }
    return 0;
}

#endif
