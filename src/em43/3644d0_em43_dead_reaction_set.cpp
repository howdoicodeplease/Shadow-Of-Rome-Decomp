// Recovered from em43.cpp: em43_dead_reaction_set at 0x3644d0, 632 bytes.
// em43_dead_reaction_set

#ifndef RECOVERED_EM43_DEAD_REACTION_SET_CPP
#define RECOVERED_EM43_DEAD_REACTION_SET_CPP

// Recovered from em43.cpp: em43_dead_reaction_set at 0x3644d0, 632 bytes.
// The em43 enemy's reaction to a killing hit. Light hits set the dying
// reaction (62) facing away from the hit. Hits 20 and 21 also create work
// 4/37 (a weapon) 40 units above it and set the other dying reaction (61).
// Every other listed hit only marks it dying. Returns 1 when a reaction
// was set.

#include "include/vu0.h"

class classOBJ_MODEL;
class classWORK_MAN;

class classWEAPON {
public:
    unsigned char _pad_0[0x18];
    unsigned char mRno0;           // +0x018
    unsigned char mRno1;           // +0x019
    unsigned char _pad_1a[0x244 - 0x1a];
    float m244;                    // +0x244
    float m248;                    // +0x248
    unsigned char _pad_24c[0x254 - 0x24c];
    float m254;                    // +0x254
    float m258;                    // +0x258
    unsigned char _pad_25c[0x384 - 0x25c];
    classWEAPON * m384;            // +0x384
    unsigned char _pad_388[0x3c0 - 0x388];
    sceVu0FVECTOR m3c0;            // +0x3c0
    short m3d0;                    // +0x3d0
    short m3d2;                    // +0x3d2
    short m3d4;                    // +0x3d4
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;             // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;                    // +0x090
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpMtx)[4][4];                  // +0x0e0
    unsigned char _pad_e4[0x468 - 0xe4];
    unsigned short mDamage_dir;            // +0x468
    unsigned char _pad_46a[0x71e - 0x46a];
    unsigned char mDie_flag;               // +0x71e
    unsigned char _pad_71f[0x738 - 0x71f];
    unsigned char mEmnpc_rno0;             // +0x738
    unsigned char _pad_739[0x778 - 0x739];
    short mDead_erase_timer;               // +0x778
};

extern classWORK_MAN DAT_004e69e0;

extern "C" int Dir_base_get(void *, int);
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
extern "C" classOBJ_MODEL * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);

#define SET_RNO(n) (*(unsigned int *)&pEm->mEmnpc_rno0 = (n))

int em43_dead_reaction_set(classEMNPC_EX * pEm, int dmg_id)
{
    classWEAPON * pWep;

    switch (dmg_id) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 15:
        pEm->mDie_flag = 3;
        Human_com_damage_set(pEm, 62, Dir_base_get(pEm->mpMtx, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        SET_RNO(0);
        return 1;
    case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
    case 14: case 16: case 17: case 18: case 19: case 23: case 24: case 27:
    case 32: case 128:
        pEm->mDie_flag = 3;
        return 0;
    case 21: case 20:
        pWep = (classWEAPON *)malloc(&DAT_004e69e0, 4, 37, 0, 0);
        if (pWep) {
            pWep->m384 = pWep;
            sceVu0CopyVector(pWep->m3c0, pEm->mPos);
            pWep->m3c0[1] += 40.0f;
            pWep->m3d0 = 0;
            pWep->m3d2 = 0;
            pWep->m3d4 = 0;
            pWep->m244 = 20.0f;
            pWep->m248 = 1.0f;
            pWep->m254 = 0.8f;
            pWep->m258 = 0.0f;
            pWep->mRno0 = 0;
            pWep->mRno1 = 6;
            pEm->mCondition2 |= 0x1000000000000UL;
        }
        pEm->mDie_flag = 3;
        pEm->mDead_erase_timer = 0;
        Human_com_damage_set(pEm, 61, Dir_base_get(pEm->mpMtx, pEm->mDamage_dir) ^ 1, 0, 10, 0);
        SET_RNO(0);
        return 1;
    }
    return 0;
}

#endif
