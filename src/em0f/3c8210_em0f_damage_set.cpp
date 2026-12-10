// Recovered from em0f.cpp: em0f_damage_set at 0x3c8210, 396 bytes.

// Recovered from em0f.cpp: em0f_damage_set at 0x3c8210, 396 bytes.
// Damage reaction for enemy 0x0f: damage type 13 also releases a hold. Every
// hit gives 10 frames of invincibility, spawns the hit effect at the hit
// position, and below half life switches the model to its damaged parts.

#ifndef RECOVERED_EM0F_DAMAGE_SET_CPP
#define RECOVERED_EM0F_DAMAGE_SET_CPP

#include "include/vu0.h"

class classEFFECT;
class classWORK_CORE;

struct HIT_WORK {
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mHit_pos;         // +0x90
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
};

class classMODEL {
public:
    void set_parts_disp(classWORK_CORE *pWork);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[0x4b];
    classMODEL mModel;              // +0x50
    unsigned char _pad_51[0x32f];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0xac];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x5b];
    signed char mHold_damage_flag;  // +0x48c
    unsigned char _pad_48d[0x40];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x265];
    signed char mDamage_blood_type; // +0x733
};

classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);

int em0f_damage_set(classEMNPC_CORE *pEm, int dmg_id)
{
    sceVu0FVECTOR pos;

    switch (dmg_id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 8:
    case 9:
    case 6:
    case 7:
    case 10:
    case 11:
    case 12:
        break;
    case 13:
        pEm->mHold_damage_flag = 0;
        break;
    case 32:
    case 128:
        break;
    }
    pEm->mMuteki_flag = 10;
    pEm->mDamage_blood_type = -1;
    sceVu0CopyVector(pos, pEm->mHit.get_hit_work_adr(0)->mHit_pos);
    Set_all_tbl_efc_pos(45, 0x800, pos);
    if (pEm->mKind == 0 && pEm->mLife < pEm->mLife_max / 2) {
        pEm->mKind = 1;
        pEm->mModel.set_parts_disp((classWORK_CORE *)pEm);
    }
    return 1;
}

#endif
