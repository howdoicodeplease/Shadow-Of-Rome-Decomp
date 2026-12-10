// Recovered from em0f.cpp: em0f_die at 0x3c8070, 336 bytes.

// Recovered from em0f.cpp: em0f_die at 0x3c8070, 336 bytes.
// Death routine for enemy type 0x0f. On the first pass it drops or kills the
// held weapon, spawns the death object at the enemy's position facing its
// heading, plays the death sound and effect, then advances. On the next pass
// it reports the kill and removes the enemy.

#ifndef RECOVERED_EM0F_DIE_CPP
#define RECOVERED_EM0F_DIE_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classEFFECT;
class classEMNPC_CORE;

class classOM {
public:
    unsigned char _pad_0[0x390];
    sceVu0FVECTOR mPos;             // +0x390
    short mRot[3];                  // +0x3a0
};

class classWEAPON {
public:
    unsigned char _pad_0[0x382];
    short mLife;                    // +0x382

    int throw_param_set(int type, classOBJ_MODEL *pObj);
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int type, unsigned int id, unsigned int a3, unsigned int a4);
};

class classENEMY_MAN {
public:
    void kill_set(classEMNPC_CORE *pEm);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x10];
    unsigned char mCtrl_type;       // +0x10
    unsigned char _pad_11[5];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x19];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x58];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x10];
    short mRot[3];                  // +0xb0
    unsigned char _pad_b6[0x466];
    classWEAPON *mpWeapon[13];      // +0x51c

    void emnpc_quit();
};

extern classWORK_MAN DAT_004e69e0;
extern classENEMY_MAN DAT_004e7ce0;

void se_call(unsigned int id, unsigned int obj, float *pos, unsigned int a3, signed char a4, unsigned char a5);
classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);

void em0f_die(classEMNPC_CORE *pEm)
{
    classOM *pOm;
    classWEAPON *pWep;
    sceVu0FVECTOR pos;

    pEm->mCondition2 |= ((unsigned long)4 << 32);
    switch (pEm->mRno2) {
    case 0:
        pWep = pEm->mpWeapon[0];
        if (pEm->mCtrl_type == 0) {
            if (pWep != 0) {
                pWep->throw_param_set(5, 0);
            }
        } else {
            if (pWep != 0) {
                pWep->mLife = -1;
            }
        }
        pOm = (classOM *)DAT_004e69e0.malloc(8, 62, 0, 0);
        if (pOm != 0) {
            sceVu0CopyVector(pOm->mPos, pEm->mPos);
            pOm->mRot[0] = 0;
            pOm->mRot[1] = pEm->mRot[1];
            pOm->mRot[2] = 0;
            se_call(0x10f090f, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        }
        pos[0] = pEm->mPos[0];
        pos[1] = pEm->mPos[1] + 90.0f;
        pos[2] = pEm->mPos[2];
        pos[3] = 1.0f;
        Set_all_tbl_efc_pos(43, 0x800, pos);
        pEm->mRno2 = 1;
        break;
    case 1:
        DAT_004e7ce0.kill_set(pEm);
        pEm->emnpc_quit();
        break;
    }
}

#endif
