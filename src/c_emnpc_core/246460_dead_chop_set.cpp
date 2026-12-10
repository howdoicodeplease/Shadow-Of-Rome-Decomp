// Recovered from c_emnpc_core.cpp: dead_chop_set at 0x246460, 500 bytes.
// dead_chop_set

#ifndef RECOVERED_DEAD_CHOP_SET_CPP
#define RECOVERED_DEAD_CHOP_SET_CPP

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::dead_chop_set at
// 0x246460, 500 bytes. Spawns the body part an enemy or NPC loses when it
// is cut apart (unless the game turns that off). The new character starts
// where this one stands, facing its way, with its resource, character
// groups, fracture flags, damage direction, cut result and burn state; it
// records the chop type and the rest flag. The weapons it carries away
// depend on the chop type, and this character's chopped parts are hidden.
// Returns the new character, or 0.

#include "include/vu0.h"

class classCHARACTER;
class classWORK_MAN;

class classEMNPC_CORE {
public:
    unsigned char mBe_flag;        // +0x00
    unsigned char mGroup;          // +0x01
    unsigned char mId;             // +0x02
    unsigned char mType;           // +0x03
    unsigned char mKind;           // +0x04
    unsigned char _pad_5[0x10 - 5];
    unsigned char mChop_type;      // +0x10
    unsigned char mChop_flag;      // +0x11
    unsigned char _pad_12[0x18 - 0x12];
    unsigned char mRes_group;      // +0x18
    unsigned char mRes_id;         // +0x19
    unsigned char mRes_type;       // +0x1a
    unsigned char mRes_kind;       // +0x1b
    unsigned char _pad_1c[0x90 - 0x1c];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb0 - 0xa0];
    short mDir[3];                 // +0xb0
    unsigned char _pad_b6[0x390 - 0xb6];
    sceVu0FVECTOR mInit_pos;       // +0x390
    short mInit_dir[3];            // +0x3a0
    unsigned char _pad_3a6[0x450 - 0x3a6];
    unsigned char mChar_group;     // +0x450
    unsigned char mHit_enable_char_group; // +0x451
    unsigned char _pad_452[0x468 - 0x452];
    unsigned short mDamage_dir;    // +0x468
    unsigned char _pad_46a[0x46e - 0x46a];
    unsigned char mCut_result;     // +0x46e
    unsigned char _pad_46f[0x6e8 - 0x46f];
    unsigned int mRest_flag;       // +0x6e8
    unsigned char _pad_6ec[0x6f8 - 0x6ec];
    unsigned char m6f8;            // +0x6f8
    unsigned char _pad_6f9[0x760 - 0x6f9];
    unsigned int mFracture_flag;   // +0x760
    unsigned char _pad_764[0x781 - 0x764];
    signed char mBurned_die_flag;  // +0x781
    void * dead_chop_set(int chop_type, unsigned int rest_flag);
};

extern int DAT_004e69e0;
extern unsigned char DAT_00551403;

extern "C" classEMNPC_CORE * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" int weapon_equip_send(classCHARACTER *, classCHARACTER *, int);
extern "C" void chop_parts_disp_off2(classEMNPC_CORE *);

void * classEMNPC_CORE::dead_chop_set(int chop_type, unsigned int rest_flag)
{
    classEMNPC_CORE * pEm;

    if (DAT_00551403 & 0x10) {
        return 0;
    }
    pEm = malloc((classWORK_MAN *)&DAT_004e69e0, 2, 240, 0, 0);
    if (!pEm) {
        return 0;
    }
    sceVu0CopyVector(pEm->mInit_pos, mPos);
    pEm->mInit_dir[0] = mDir[0];
    pEm->mInit_dir[1] = mDir[1];
    pEm->mInit_dir[2] = mDir[2];
    pEm->mRes_group = mGroup;
    pEm->mRes_id = mId;
    pEm->mRes_type = mType;
    pEm->mRes_kind = mKind;
    pEm->mChop_type = chop_type;
    pEm->mChar_group = mChar_group;
    pEm->mHit_enable_char_group = mHit_enable_char_group;
    pEm->mFracture_flag = mFracture_flag;
    pEm->mDamage_dir = mDamage_dir;
    pEm->mCut_result = mCut_result;
    pEm->mBurned_die_flag = mBurned_die_flag;
    pEm->mChop_flag = 1;
    pEm->mRest_flag = rest_flag;
    pEm->m6f8 = 1;
    switch (chop_type) {
    case 0:
        weapon_equip_send((classCHARACTER *)this, (classCHARACTER *)pEm, 10);
        break;
    case 1:
        weapon_equip_send((classCHARACTER *)this, (classCHARACTER *)pEm, 0);
        break;
    case 2:
        weapon_equip_send((classCHARACTER *)this, (classCHARACTER *)pEm, 1);
        break;
    case 3:
        weapon_equip_send((classCHARACTER *)this, (classCHARACTER *)pEm, 10);
        weapon_equip_send((classCHARACTER *)this, (classCHARACTER *)pEm, 0);
        weapon_equip_send((classCHARACTER *)this, (classCHARACTER *)pEm, 1);
        weapon_equip_send((classCHARACTER *)this, (classCHARACTER *)pEm, 6);
        weapon_equip_send((classCHARACTER *)this, (classCHARACTER *)pEm, 7);
        break;
    }
    chop_parts_disp_off2(this);
    return pEm;
}

#endif
